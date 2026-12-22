<p align="center"><img src="assets/cover-en.png" alt="TeleVip Native — a native Windows client" width="100%"></p>
<p align="center"><a href="README.md">简体中文</a> · <b>English</b></p>
<h1 align="center">TeleVip Native</h1>
<p align="center">A native Windows control panel for Telegram Desktop enhancements · <b>Built for Telegram Desktop 7.3.5 (Windows x64)</b></p>
<p align="center"><img src="assets/badges-en.png" alt="Windows x64 · MIT desktop source · Private Hook core" width="680"></p>
<p align="center"><a href="https://github.com/ldxm666/TeleVip-Desktop/releases/tag/v2026.12.22.1"><b>Download v2026.12.22.1 Stable</b></a>　·　<a href="#supported-telegram-version--installers"><b>Telegram 7.3.5 Installers</b></a>　·　<a href="TRIAL_KEYS.md#claim-and-use"><b>100 Free 7-Day Weekly Keys</b></a>　·　<a href="https://t.me/MapAdkillerr">Release channel</a>　·　<a href="#help-and-feedback">Help</a></p>

---

TeleVip Native brings feature controls, online licensing and common tools into one native desktop interface. Its visual language is inspired by WhiteSur, with light and dark themes, English and Simplified Chinese, and consistent transitions throughout the app.

> **Desktop source is now public under MIT; the core Hook remains private.** This repository includes the native interface, motion, themes, translation tools, licensing client and tests. The official Windows client remains available as a stable release. See [source scope](SOURCE_SCOPE.md) and [build instructions](BUILDING.md).

> **v2026.12.22.1 stable:** fixes unexpected license drops (Cloudflare Tunnel HTTPS 443 routing, 24-hour signed leases, 7-day server sessions, automatic proxy-to-direct fallback, and same-device renewal fix) and overhauls Hide Online (instant post-activity offline push after sending messages/reactions/edits, reactive `self->_lastseen` drift guard, removal of idle 30-minute last-seen refreshes, multi-account support, and full MTProto wrapper unwrapping). Includes **100 free 7-day weekly keys** and **official Telegram Desktop 7.3.5 x64 installers**. See the [changelog](CHANGELOG.en.md).

## Supported Telegram Version & Installers

> [!IMPORTANT]
> **Exact supported build: `Telegram Desktop 7.3.5.0` (Windows x64)**
>
> - **Target executable**: `Telegram.exe` (x64, version `7.3.5.0`, `250,955,816` bytes)
> - **Verified SHA-256**: `2BD165EA75BF5588CBCB5A808321090EA6AD8D5CA4435339790A8D67F46FF1A2`
> - **Fail-closed safety**: Low-level hooks verify exact instruction pre-images before patching. Other Telegram versions fail closed safely without crashing, though version-pinned hooks will stay inactive.

Official unmodified **Telegram Desktop 7.3.5 x64** packages (mirrored directly from `telegramdesktop/tdesktop` `v7.3.5`) are attached to our [v2026.12.22.1 Release](https://github.com/ldxm666/TeleVip-Desktop/releases/tag/v2026.12.22.1):

| Package | Filename | Direct Download |
| --- | --- | --- |
| **Windows x64 Installer (Recommended)** | `td-setup-win-x64-7.3.5.exe` | [Download Installer](https://github.com/ldxm666/TeleVip-Desktop/releases/download/v2026.12.22.1/td-setup-win-x64-7.3.5.exe) |
| **Windows x64 Portable ZIP** | `td-portable-win-x64-7.3.5.zip` | [Download Portable ZIP](https://github.com/ldxm666/TeleVip-Desktop/releases/download/v2026.12.22.1/td-portable-win-x64-7.3.5.zip) |

**Tip:** After installing Telegram 7.3.5, disable automatic updates under Telegram `Settings → Advanced` (or enable "Hide update prompt" in TeleVip) so Telegram does not auto-upgrade past 7.3.5.

## Explore the source

| Read | Build | Use |
| --- | --- | --- |
| [Native desktop source](src) · [MIT license](LICENSE) | [Build the UI preview](BUILDING.md) · `build.cmd` · `test.cmd` | [Official stable client](https://github.com/ldxm666/TeleVip-Desktop/releases/latest) |

Hook / detour implementations, injection, target memory patches and production IPC stay private. Public builds run an independent UI preview; they cannot rebuild the complete official executable. The [scope document](SOURCE_SCOPE.md) explains the boundary.

## Free license keys

### Option 1: Claim directly on GitHub — 100 new 7-day weekly keys (2026-12-22)

🎁 **[Open the 100 free weekly key list →](TRIAL_KEYS.md#claim-and-use)**

No group membership is required for this public batch. Each key lasts **7 days (168 hours) from first activation**, binds to one Windows device, supports seamless same-device restarts and renewal, and is available first come, first served. Claim status is not updated live.

### Option 2: Daily bot check-in

**Join the community release channel, then check in with the bot to receive a free license key.**

1. Join [Ldxm666 插件通知群 · release channel](https://t.me/MapAdkillerr).
2. Open the [free-key bot](https://t.me/TeleVip_ldxm666_bot) and press **Start**.
3. Send `/checkin` in the bot's **private chat**. Each Telegram account can claim one key per day, using the **Asia/Shanghai (UTC+8)** calendar date.
4. Enter the received key on the client's cloud activation screen.

**Status: the bot is live. Private check-ins are available while stock lasts.**

Repeated check-ins return the same key for that day and do not consume more stock. An empty inventory does not use up your daily claim: try again after a restock. The bot states the key's validity period; the initial stock consists of one-day time keys, starting on first activation. Keys bind to the Windows device on first activation. Keep them private.

## Interface preview

| Light theme | Dark theme |
| :---: | :---: |
| ![Light desktop interface](assets/desktop-light.png) | ![Dark desktop interface](assets/desktop-dark.png) |
| ![Light activation screen](assets/activation-light.png) | ![Dark activation screen](assets/activation-dark.png) |

The screenshots show Simplified Chinese; the app also supports English.

## Features and experience

| Area | What to expect |
| --- | --- |
| Native desktop UI | C++ / Direct2D / DirectWrite, with no Electron or WebView runtime dependency |
| Organized controls | Ghost, network, stories, account, messages, tools, advanced, differences and support pages |
| Online licensing | License verification followed by module signature and file-hash checks |
| Consistent interactions | Custom window controls, hover and press feedback, focus transitions and reduced-motion support |
| Appearance and language | Light / dark themes, accent colors, English / Simplified Chinese and keyboard navigation |
| Support and community | WeChat / Alipay donation codes, QR export and Telegram community links |

## Download and get started

**Requirements: Windows 10 / 11 x64 and an internet connection.**

1. Visit [GitHub Releases](https://github.com/ldxm666/TeleVip-Desktop/releases) and download the Windows x64 ZIP for the intended version.
2. Extract the entire ZIP to a writable folder; do not run the app directly inside the archive.
3. Run `TeleVipNative.exe` and activate it with a valid key.
4. Select the target Telegram Desktop process in the app, then enable compatible features as needed.

The ZIP includes the client, user instructions and third-party notices. It does not include a side-loaded Hook DLL. The current binary is **not Authenticode signed**. Verify the source of your download and compare its hash with `SHA256SUMS.txt` in the same Release.

```powershell
Get-FileHash .\TeleVipNative.exe -Algorithm SHA256
```

The current verification covers activation, themes, keyboard navigation, QR export, transitions and cloud signature checks. Injection into the maintainer's existing Telegram process was **not rerun in this round**. Follow the compatibility notes for your Telegram version.

## Keyboard shortcuts

| Action | Shortcut |
| --- | --- |
| Switch pages | `Ctrl + 1` through `Ctrl + 9` |
| Next page | `Ctrl + Tab` |
| Move between native controls | `Tab` |
| Submit the activation key | `Enter` |

## Help and feedback

<details>
<summary><b>Why does the app need an internet connection?</b></summary>

The card validity period and the short signed session are separate. Temporary network failures retry with bounded backoff and do not immediately revoke a valid session. After the signed lease expires, features pause while the original switch settings are kept; a successful reconnection restores them automatically. A genuinely expired, disabled or mismatched card is still rejected. Existing injected modules or static memory changes may remain until the target process restarts.
</details>

<details>
<summary><b>Why did another check-in return the same key?</b></summary>

An account receives one key per UTC+8 calendar day. Repeating `/checkin` retrieves that day's original key. If message delivery fails, the assignment is kept and the key is never returned to the pool for another person. Out-of-stock attempts do not consume a daily claim.
</details>

<details>
<summary><b>What if I change computers or see a device-binding error?</b></summary>

Keys bind to the current Windows device. Contact the maintainer through the release channel for binding support. Never post your key, device identifier or account credentials publicly.
</details>

<details>
<summary><b>Does every feature work with every Telegram version?</b></summary>

No. Low-level features depend on target-version compatibility. Some items remain experimental; follow the app's labels and the relevant release notes.
</details>

Report reproducible issues through [Issues](https://github.com/ldxm666/TeleVip-Desktop/issues) or the [release channel](https://t.me/MapAdkillerr). Include the Windows, TeleVip Native and Telegram Desktop versions, steps to reproduce and redacted screenshots. Do not upload keys, tokens, session files or private conversations.

## Support development

Donations are voluntary and **do not automatically grant a license key**.

| WeChat support | Alipay support |
| :---: | :---: |
| <img src="assets/wechat-support.png" alt="WeChat donation code" width="220"> | <img src="assets/alipay-support.png" alt="Alipay donation code" width="220"> |

## Releases and licensing

- See the [English changelog](CHANGELOG.en.md) and [client releases](https://github.com/ldxm666/TeleVip-Desktop/releases).
- Source included in this repository is MIT-licensed; the private Hook and official proprietary components are not covered by that grant. See [LICENSE](LICENSE), [source scope](SOURCE_SCOPE.md) and [distribution terms](DISTRIBUTION.md). Third-party rights are retained.
- The visual design references [WhiteSur GTK Theme](https://github.com/vinceliuice/WhiteSur-gtk-theme). Its MIT notice is retained in [THIRD_PARTY_NOTICES](THIRD_PARTY_NOTICES.txt).
- Cloud licensing is adapted from [luckinhappykami](https://github.com/gaofee/luckinhappykami). The server is not distributed in this repository.
- This is an independent project with no official affiliation with Telegram. Keeping the core private and delivering modules online cannot guarantee protection against reverse engineering.

<p align="center">TeleVip Native · A native interface, clear controls, steady improvements.</p>
