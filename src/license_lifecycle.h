#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace tv::license {

enum class FailureKind { None, Transient, SessionLost, Rejected, InvalidResponse, RestartRequired };

struct RequestFailure {
    FailureKind kind = FailureKind::Transient;
    std::uint32_t http = 0;
    std::uint32_t winhttp = 0;
    unsigned retry_after = 0;
};

inline FailureKind classify_http(bool refresh, std::uint32_t status, std::string_view reason) {
    if (status == 200) return FailureKind::None;
    if (status == 401 || (refresh && status == 403 && reason != "license_invalid"))
        return FailureKind::SessionLost;
    if (status == 403 || (!refresh && status == 400)) return FailureKind::Rejected;
    return FailureKind::Transient;
}

inline bool should_retry_direct_winhttp(std::uint32_t winhttp_error) noexcept {
    switch (winhttp_error) {
    case 12002: // ERROR_WINHTTP_TIMEOUT
    case 12007: // ERROR_WINHTTP_NAME_NOT_RESOLVED
    case 12015: // ERROR_WINHTTP_LOGIN_FAILURE
    case 12017: // ERROR_WINHTTP_OPERATION_CANCELLED
    case 12029: // ERROR_WINHTTP_CANNOT_CONNECT
    case 12030: // ERROR_WINHTTP_CONNECTION_ERROR
    case 12031: // ERROR_WINHTTP_RESEND_REQUEST / RESET
    case 12152: // ERROR_WINHTTP_INVALID_SERVER_RESPONSE
    case 12175: // ERROR_WINHTTP_SECURE_FAILURE
    case 12178: // ERROR_WINHTTP_AUTO_PROXY_SERVICE_ERROR
        return true;
    default:
        return false;
    }
}

// Compute a bounded local lease duration (seconds) from a signed expiry epoch.
// Preferring the TLS-authenticated HTTP Date header as `reference_now` makes
// validation immune to Windows clock drift while still rejecting expired or
// out-of-range leases fail-closed.
inline std::uint64_t compute_lease_seconds(
    std::uint64_t expires, std::uint64_t reference_now, std::uint64_t max_lease_seconds = 86400) noexcept {
    if (reference_now == 0 || expires <= reference_now) return 0;
    const auto delta = expires - reference_now;
    if (delta > max_lease_seconds + 600) return 0;
    return std::min<std::uint64_t>(delta, max_lease_seconds);
}

struct RenewalDecision {
    bool terminal = false;
    unsigned delay_seconds = 60;
};

class RenewalPolicy {
public:
    void succeeded() noexcept { failures_ = 0; }
    RenewalDecision failed(FailureKind kind, unsigned retry_after = 0) noexcept {
        if (kind == FailureKind::Rejected || kind == FailureKind::RestartRequired) return {true, 0};
        constexpr std::array<unsigned, 5> backoff{5, 10, 20, 30, 60};
        const unsigned delay = backoff[std::min(failures_, backoff.size() - 1)];
        if (failures_ < backoff.size() - 1) ++failures_;
        return {false, std::max(delay, retry_after)};
    }
private:
    std::size_t failures_ = 0;
};

// Desired feature settings survive a lease pause, including an intentional all-off state.
class SuspendedFeatures {
public:
    bool suspend(std::uint32_t current) noexcept {
        if (paused_) return false;
        saved_ = current;
        paused_ = true;
        return true;
    }
    std::optional<std::uint32_t> resume() noexcept {
        if (!paused_) return std::nullopt;
        paused_ = false;
        return saved_;
    }
    bool paused() const noexcept { return paused_; }
    std::uint32_t preferred(std::uint32_t current) const noexcept { return paused_ ? saved_ : current; }
private:
    bool paused_ = false;
    std::uint32_t saved_ = 0;
};
} // namespace tv::license
