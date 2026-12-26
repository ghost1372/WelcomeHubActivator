# WelcomeHubActivator

A PS5 ELF payload that enables the Welcome Hub.

![WelcomeHubActivator](https://raw.githubusercontent.com/ghost1372/App-Resources/refs/heads/main/PS5-Payloads/WelcomeHubActivator/1.png)

## Requirements

- A PS5 payload loader capable of running this ELF and a console running supported firmware `10.00`–`13.60`.
- You need to perform fake account activation and fake sign-in beforehand. You can use [**ProsperoManager**](https://github.com/notmaj0r/ProsperoMgr/releases/) to complete both steps.

> [!NOTE]
> Firmware 14.40 and 14.42 are experimental. The payload starts and activates the hub on 14.42, but it has only been tried on one console. That console later reported a corrupted database and rebuilt it; the cause is not known. Back up your saves first.

> [!IMPORTANT]
> This payload supports PS5 firmware 10.00–13.60. Welcome Hub was introduced in firmware 10.00+, so it is not available on firmware versions below 10.00. Therefore, the Welcome Hub cannot be activated on those versions.

> [!WARNING]
> If Welcome Hub fails to activate, your console may need a **System Feature Update**. This is different from a regular **System Software Update**.
>
> 1. Disable automatic downloads and installation of system software updates.
> 2. Connect your console to the internet.
> 3. Check for available **System Feature Updates** and install them if necessary.
> 4. **Important:** Make sure you do not download or install a regular System Software Update, as this may update your console's firmware.

## How to Use

1. Download the latest `WelcomeHubActivator.elf` from the [GitHub Releases](https://github.com/ghost1372/WelcomeHubActivator/releases) page.
2. Send the ELF to your PS5 using [Payload Sender](https://github.com/ghost1372/payloadsender) or [payload manager](https://github.com/itsPLK/ps5-payload-manager) payload.
3. Wait for the payload's web page to open, then switch the toggle on.
4. The Home UI restarts by itself after every toggle (only `SceShellUI` is restarted; the jailbreak is kept), so the change shows up right away. If the page reports that the restart failed, sign out and sign in again.


## How to compile

> [!Note]
> You need Linux, but You can use Windows and WSL2 to compile this project.

1. Install or prepare the [PS5 Payload SDK](https://github.com/ps5-payload-dev/sdk).

2. From the project directory, run:

   ```sh
    make
   ```

The output is `WelcomeHubActivator.elf`.

> [!TIP] 
> Creates a backup of `/system_data/priv/mms/app.db` at `/system_data/priv/mms/app.bckdb` before making any modifications, allowing the original database to be restored if anything goes wrong.

### Staying activated

When the toggle is on, the payload also installs two small SQLite triggers per user in `app.db` (`whact_u_<user>` and `whact_i_<user>`). If the console later rewrites the Welcome Hub row (a system update, a re-inserted icon) and hides it, the trigger puts `visible` back to `1`. Switching the toggle off removes the triggers first, so the console behaves exactly as it did before.

On every launch the payload re-checks this: if the hub is switched on, any hidden row is repaired, missing triggers are re-installed (for example for a user added since), and `SceShellUI` is restarted automatically when a row had to be repaired. If you already enabled the hub with an older version, just run the new payload once: no off/on cycle is needed. If you switched the hub off, the payload leaves it off.

> [!TIP]
> You only need to inject the payload once. After activation, the changes persist even if you restart or shut down your PS5. You don’t need to run the payload again.

> [!Warning]
> The images are just photos from Google. Online features won't be available until you sign in to PSN. Only the Storage, Controller, Trophy, and Animated Background widgets work offline.

<img width="1600" height="900" alt="image" src="https://github.com/user-attachments/assets/129af97d-9bba-460b-9b35-c505863018a3" />

<img width="739" height="415" alt="image" src="https://github.com/user-attachments/assets/834854b5-0972-485d-86c6-d78c25990207" />
