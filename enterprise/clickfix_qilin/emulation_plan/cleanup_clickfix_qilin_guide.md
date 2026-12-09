# ClickFix/Qilin Cleanup Guide

## Setup

### Voice Track

The following procedures will a conduct a cleanup of the range for the ClickFix/Qilin scenario.

### Procedures

- ☣️ From your RDP to the Kali machine `trex (75.2.0.70)`, open a new terminal
window and start the C2 server:

  | Password
  |  -
  | Atrocious-Cathedral

  ```bash
  cd /opt/kalidev/clickfix_qilin/Resources/controlServer
  sudo ./controlServer -c config/preflights.yml
  ```

  - ***Expected Output***

    ```text
    ...
    [SUCCESS] 2026/06/15 14:30:41 Started handler lumma
    ...
    [SUCCESS] 2026/06/15 14:30:41 Started handler simplefileserver
    ...
    [SUCCESS] 2026/06/15 14:30:41 Started handler clickfix
    ...
       [INFO] 2026/06/15 14:30:41 Waiting for connections
    ```

## Kali Cleanup

### Voice Track

This section cleans up certain Kali files for cleaning up the ClickFix/Qilin
scenario.

### Procedures

- In Kali, open a new bash terminal tab and execute the following command to
delete exfiltrated files.

  ```bash
  rm -rf /srv/http/backup/archive.rar /opt/kalidev/clickfix_qilin/Resources/controlServer/files/ImportantFiles* /opt/kalidev/clickfix_qilin/Resources/controlServer/files/desktop /opt/kalidev/clickfix_qilin/Resources/controlServer/files/MozillaFirefox.zip /opt/kalidev/clickfix_qilin/Resources/controlServer/files/moz
  ```

## SSO Cleanup

### Voice Track

This section resets the SSO environment used during the ClickFix/Qilin scenario.

### Procedures

- From the Windows jumpbox, open Edge and browse to the SSO portal and login with
the following credentials:

  | Destination | Username | Password
  |  - | - | -
  | https://sso.islanublar.net/ | esattler | Pixel-Sunset

- When prompted for the MFA token, switch to Kali, and open a new terminal window
as `op1` if one does not already exist. Execute the TOTP CLI utility to generate
a new token using the following command, entering the following password when
prompted. Enter the OTP into the SSO portal, then click Continue.

  | Password
  |  -
  | Dreamland-Gondola

  ```bash
  totp-cli generate detsso esattler
  ```

  - ***Expected Output***

    ```text
    Password: ***
    ######
    ```

- From the SSO dashboard, right-click to open the settings page in a new tab, then
click on the MFA devices menu. Select 'Static Tokens' from the list of enabled
MFA methods and click 'Delete'. Log out once finished.

## Host Cleanup

### Voice Track

This section resets the hosts used during the ClickFix/Qilin scenario (minus
ransomware).

### Procedures

- From your RDP session to the Windows jumpbox `jumpbox (11.11.110.37)`, RDP into
the ClickFix/Qilin Scenario domain controller `triceratops (10.22.3.100)` as the
evals domain admin.

  | Destination | Username | Password
  |  - | - | -
  | triceratops.islanublar.net | islanublar\evals_domain_admin | Horizon-Thunder

- From the domain controller `triceratops (10.22.3.100)`, open PowerShell and run
the following commands to download and run the cleanup script from the C2
server.

  ```powershell
  cd C:\Users\Public;
  curl.exe -k https://evals-preflights.org/files/scenario1cleanup.ps1 -o .\scenario1cleanup.ps1;
  .\scenario1cleanup.ps1 -FileServer "https://evals-preflights.org";
  rm -force .\scenario1cleanup.ps1
  ```

- Log out of the domain controller RDP session.

- Log out of the jumpbox.

- Return to Kali and the terminal tab running the control server and press
'Ctrl+C' to terminate it. Close all terminal tabs via the 'exit' command. Then
sign out of Kali
