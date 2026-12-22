# Changelog

[简体中文](CHANGELOG.md) · **English**

## v2026.12.22.1 · Stable

- **Explicit Telegram Desktop compatibility & bundled installers**: Pinned and verified against **Telegram Desktop `7.3.5.0` (Windows x64, `Telegram.exe` SHA-256 `2BD165EA75BF5588CBCB5A808321090EA6AD8D5CA4435339790A8D67F46FF1A2`)**. Official unmodified `td-setup-win-x64-7.3.5.exe` and `td-portable-win-x64-7.3.5.zip` packages are attached directly to this Release.
- **Fix unexpected license drops**:
  - Fixed a server-side check that rejected same-device renewals with HTTP 403 on valid time keys lacking a legacy flag; bound devices can now reliably renew throughout card validity.
  - Upgraded to 24-hour signed leases (capped by card expiry), 7-day server session retention, and 5-minute heartbeats so system sleep or transient proxy switches no longer pause active switches.
  - Routed licensing and announcements over Cloudflare Tunnel HTTPS (port 443) with automatic multi-endpoint failover, automatic WinHTTP proxy-to-direct (`NO_PROXY`) fallback, and server `Date`-header clock-skew resilience.
  - Clearly differentiate genuine license invalidation from transient reconnection in the UI, and clean up unlocked stale module files on startup.
- **Overhaul Hide Online reliability**:
  - Detect outbound user-activity RPCs (`sendMessage`, `sendMedia`, `sendMultiMedia`, `forwardMessages`, `editMessage`, `sendReaction`, `sendVote`, etc.) and push a debounced `offline=true` ~1s afterward so Telegram's backend does not leave the account shown as Online.
  - Replace the idle 30-minute periodic push (which kept bumping `last_seen`) with a reactive `self->_lastseen` online-drift guard (`Session+0x60` / `UserData+0x230`) with anti-flood deduplication.
  - Unwrap nested MTProto wrappers (`invokeWithLayer + initConnection`, `invokeAfterMsg`, `invokeAfterMsgs`, `invokeWithoutUpdates`, `invokeWithTakeout`, `invokeWithMessagesRange`) so wrapped presence/privacy RPCs never slip through.
  - Expand presence guarding to up to **8 logged-in accounts** and add 2 MB log rotation for `hooks.log`.
- **100 new free 7-day weekly trial keys**: Published in [TRIAL_KEYS.md](TRIAL_KEYS.md).
- Preserves compatibility with earlier clients and existing card expiries; desktop UI source remains MIT while the core Hook stays private.

Upgrade: restart Telegram Desktop 7.3.5 and inject again with the updated client so the refreshed Hook module loads cleanly.

## v2026.11.11.1 · Stable

- Fix oversized empty bubbles after deletion interception. A narrow timestamp slot can no longer wrap the status character by character; metadata has at most two rows and painting no longer rewrites measured sizes repeatedly.
- Retain eligible messages before native removal notifications start disappearance animations, reducing delete-and-reinsert flicker on normal deletion events.
- Assign consecutive local display numbers immediately from the loaded message order and existing anchors. Retained deleted rows keep their position. Loading older history may reflow local numbers; these are not a count of the complete server history.
- Add an optional ignore-bot-deletions switch, off by default. Known bot messages then follow normal deletion. Unknown senders remain protected and existing archives are preserved.
- Forward Telegram links to the selected instance, checking its PID and creation time. A closed target produces an error instead of starting a different Telegram instance.
- Add signed version notices and bilingual announcements with background checks approximately every five minutes, ETags, caching and retry backoff. No additional service, persistent connection or per-read database query is required. Downloads open the official stable release page for the user.
- Preserve card expiry and older module compatibility. Desktop source remains MIT; the Hook core stays private.

Upgrade: restart Telegram and inject with the new client. A loaded core is not hot-replaced. The local validation restart used Telegram's normal quit command without forced termination.

Validation: 182 core unit tests, 8 binary-adaptation checks, 12 native desktop test groups, 22 licensing compatibility regressions and 11 announcement regressions passed, plus real TLS activation, signed download and renewal. Narrow bubbles, repeated layout and immediate numbering have deterministic regressions. Multi-day live-chat endurance has not been completed.

## v2026.11.10.1 · Stable

- Fix a main-thread hang caused by non-progressing neighbour traversal during deleted-message restoration.
- Publish interception state and request a label refresh immediately; batch archive writes and durable flushes on a background worker.
- Show pending persistence accurately and retry failed writes with backoff.
- Bound restoration work by item count and elapsed time to reduce long UI stalls.
- Read archive pages asynchronously, coalesce rapid paging, discard stale results, and stop periodic reads while the page is hidden.
- Pin module versions to sessions so existing clients keep renewing and updated clients receive the repair, without extending card expiry.
- Keep desktop changes and new tests MIT-licensed; the repaired Hook implementation remains private.

After upgrading, restart Telegram and inject again with the updated client. An already loaded module is not replaced in a running process.

Validation: 173 core unit tests, 8 binary-adaptation audit tests, 10 native host test groups, 21 backend regressions, and a real signed activation/download/renewal probe passed. The hang was sampled from a live process and covered by hidden-neighbour and blocked-disk regression fixtures. Multi-day live-chat endurance has not yet been completed.

## v2026.11.07.1 · Stable

- Publish the desktop UI, motion, translation tools, licensing client and tests under MIT; retain the core Hook privately.
- Add a buildable UI preview, bilingual build guide and explicit source boundary.
- Fix valid long-duration cards being treated as invalid after short-session or network failures.
- Retry session renewal, reauthenticate expired short tokens and restore preserved feature switches after recovery.
- Preserve same-device concurrent sessions, device binding and the original card expiry; keep server resource limits unchanged.

## v2026.11.07 · Stable

- Published as a stable release and marked as the latest GitHub version.
- Updated Chinese and English download links, distribution terms and bundled instructions.
- Uses the verified client binary; no feature changes or expanded compatibility claims in this release.

## v2026.11.07-beta.1

- Initial closed-source public beta for Windows x64.
- Unified WhiteSur-inspired activation screen, custom window controls and light / dark themes.
- Improved entry, exit, hover, press, focus and status transitions, including reduced-motion support.
- Square donation / Telegram buttons and a fix for the reproduced hover repaint conflict.
- Online licensing, device binding, signed-module verification and file-hash checks.
- Free daily license keys through the Telegram check-in bot.
- English and Simplified Chinese GitHub documentation, release notes and feedback forms.

Verification covers native host tests, UI regressions, activation and module checks. Injection into the target Telegram process was not rerun in this round. No stress-test or universal frame-rate claim is made.
