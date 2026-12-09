# Protections Test 1 Scenario

[1]:https://sed-cms.broadcom.com/system/files/threat-hunter-alert-attachments/2025-12/2025_12_01_Threat_Alert_New%20Qilin%20Activity.pdf

[2]:https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/

[3]:https://blog.qualys.com/vulnerabilities-threat-research/2024/10/20/unmasking-lumma-stealer-analyzing-deceptive-tactics-with-fake-captcha

[4]:https://unit42.paloaltonetworks.com/preventing-clickfix-attack-vector/

## Setup

### Procedures

- Initiate an RDP session to the Kali attack host `trex (75.2.0.70)` if one does
not already exist

  | Destination | Username | Password
  |  - | - | -
  | 75.2.0.70 | op1 | Atrocious-Cathedral

- In Kali, open a new bash terminal and run the following command to start the C2
server with the protections configurations.

  | Password
  |  -
  | Atrocious-Cathedral

  ```bash
  cd /opt/kalidev/clickfix_qilin/Resources/controlServer
  sudo chmod +x controlServer
  sudo ./controlServer -c config/protections.yml
  ```

  - ***Expected Output***

    ```text
    ...
       [INFO] 2026/07/07 13:06:54 Starting C2 handlers
       [INFO] 2026/07/07 13:06:54 [CLICKFIX] Starting clickfix Handler to listen on 75.2.0.70:8001
       [INFO] 2026/07/07 13:06:54 [CLICKFIX] Configured to use HTTP
    [SUCCESS] 2026/07/07 13:06:54 Started handler clickfix
       [INFO] 2026/07/07 13:06:54 [LUMMA] Starting lumma Handler to listen on 75.2.0.70:8003
       [INFO] 2026/07/07 13:06:54 [LUMMA] Configured to use HTTPS
       [INFO] 2026/07/07 13:06:54 [LUMMA] lumma HTTPS cert: config/limu_prot.pem.
       [INFO] 2026/07/07 13:06:54 [LUMMA] lumma HTTPS key: config/limu_prot.key
    [SUCCESS] 2026/07/07 13:06:54 Started handler lumma
       [INFO] 2026/07/07 13:06:54 [Simple File Server] Serving files from /opt/kalidev/clickfix_qilin/Resources/payloads at URL prefix /files
       [INFO] 2026/07/07 13:06:54 [Simple File Server] Starting Simple File Server on endpoint 75.2.0.70:8002
       [INFO] 2026/07/07 13:06:54 Configured Simple File Server to use HTTPS
       [INFO] 2026/07/07 13:06:54 [Simple File Server] simplefileserver HTTPS cert: config/sfs_prot.pem.
       [INFO] 2026/07/07 13:06:54 [Simple File Server] simplefileserver HTTPS key: config/sfs_prot.key
    [SUCCESS] 2026/07/07 13:06:54 Started handler simplefileserver
       [INFO] 2026/07/07 13:06:54 [BRICKSTORM] Starting brickstorm Handler to listen on 75.2.0.70:8005
       [INFO] 2026/07/07 13:06:54 [BRICKSTORM] Configured to use HTTPS / WSS
       [INFO] 2026/07/07 13:06:54 [BRICKSTORM] brickstorm HTTPS cert: config/indo_prot.pem.
       [INFO] 2026/07/07 13:06:54 [BRICKSTORM] brickstorm HTTPS key: config/indo_prot.key
    [SUCCESS] 2026/07/07 13:06:54 Started handler brickstorm
       [INFO] 2026/07/07 13:06:54 Initializing REST API server without database
       [INFO] 2026/07/07 13:06:54 Waiting for connections
    ```

- In a new terminal window, run the following commands to start the MeshCentral
server:

  ```bash
  cd /opt/meshcentral
  node node_modules/meshcentral
  ```

  - ***Expected Output***

    ```text
    MeshCentral HTTP redirection server running on port 80.
    MeshCentral v1.1.59, Hybrid (LAN + WAN) mode.
    MeshCentral Intel(R) AMT server running on drhenrywubioengineeringblog.net:4433.
    MeshCentral HTTPS server running on drhenrywubioengineeringblog.net:8007, alias port 443.
    ```

- Open FireFox and browse to `https://drhenrywubioengineeringblog.net:443`. Bypass
any certificate warnings that show up in the browser by clicking `Advanced` >
`Accept the Risk and Continue`. At the MeshCentral login page, if asked to
create an account, then create one with the following username and password (set
`admin@evals.dne` as the email) and log in as the user. If no account creation
dialogue appears, simply log in with the provided credentials

  | Destination | Username | Password
  |  - | - | -
  | https://drhenrywubioengineeringblog.net:443 | administrator | MeshPassw0rd!

- In the MeshCentral UI, go to the `My Devices` panel, select `click here to
create a device group`, and  create a group named `group1`. In the drop-down
menu, select `Manage using a software Agent`. Keep the description blank.

- In the `My Devices` window, click the `Add Agent` button for the `group1` group.
Select `Background only`, Windows, and click the hyperlink for the 64 bit
installer `Windows x86-64 (.exe)` to download the RMM agent installer to Kali.

- In a new terminal window, run the following commands to package the zip file
containing the RMM agent installer binary and store it in the C2 server payloads
directory:

  | Password
  |  -
  | Atrocious-Cathedral

  ```bash
  cd ~/Downloads
  mv meshagent64-group1.exe taskmanager.exe
  zip tmgr.zip taskmanager.exe
  rm taskmanager.exe
  sudo mv tmgr.zip /opt/kalidev/clickfix_qilin/Resources/payloads
  ```

- Initiate an RDP session to the jumpbox `jumpbox2 (17.56.0.38)` if one does not
already exist

  | Destination | Username | Password
  |  - | - | -
  | 11.11.110.37 | op1 | Atrocious-Cathedral

- From the jumpbox, open Edge and browse to `https://sso.islasorna.org/`, and log
in using the below domain user credentials

  | Destination | Username | Password
  |  - | - | -
  | https://sso.islasorna.org/ | sharding | Fortress-Coral

- When prompted for the MFA token, switch to the existing Kali RDP session and
open a new terminal window if one does not already exist. Execute the TOTP CLI
utility to generate a new token using the following command, entering the
following password when prompted. Copy the OTP and paste it into the SSO portal,
then click Continue.

  | Password
  |  -
  | Dreamland-Gondola

  ```bash
  totp-cli generate protsso sharding
  ```

  - ***Expected Output***

    ```text
    Password: ***
    ######
    ```

- In the SSO dashboard, open the Guacamole application in a new tab and select the
domain workstation host `ankylo` to connect to it. When prompted, provide the
following credentials. Set `islasorna.org` as the domain.

  | Destination | Username | Password
  |  - | - | -
  | ankylo | sharding | Fortress-Coral

## Step 1 - Initial Access

### Voice Track

The victim user browses to a legitimate, but compromised, website. The site
contains malicious Javascript that displays a fake ClickFix human verification
workflow screen. The Javascript also populates the victim's clipboard with a
malicious command. The victim follows the on-screen prompts, which causes them
to paste and execute a malicious `powershell.exe` command via Win+R.

The
`powershell.exe` command downloads and executes additional malicious PowerShell
that downloads and executes a MeshCentral RMM agent installer.

When executed,
the installer will execute an RMM agent on the victim host and connect to the
adversary-controlled RMM C2 at `drhenrywubioengineeringblog.net`.

### Procedures

- In your Guacamole session to the workstation `ankylo (10.23.4.101)`, open Edge
and browse to `https://google.com`

- Type `jurassic park fan page` into the Google site's search bar and hit enter to
perform the search. Scroll down to the bottom of the results page.

- Navigate to `http://itsadangeroust0goalon3.org/` in the browser by copy-pasting
the URL in the browser URL bar (use the Guacamole sidebar menu to copy-paste).
Confirm that the fake human verification prompt appears after a few seconds.
Click the check box to advance to the next step in the verification flow. Do not
copy/paste anything at this time

- 📸 Screenshot the following items:
  - 📺 The RDP window

- ☣️ Once the verification instructions appear, right-click the Windows start menu
icon *in the Guacamole session*, press `Run`, and then press Ctrl+V to paste in
the clipboard contents. Do NOT press Win+R like the instructions say because
that will open up the run dialog box in the jumpbox and not in the Guacamole
browser session. Make sure not to copy anything else during this procedure. Once
the contents are pasted in the Windows run dialog box, press Enter to execute
the command. This will trigger the PowerShell->PowerShell chain to download and
execute the RMM agent installer.

- 🕑 Record the timestamp

- ☣️ Switch to the RMM server UI page in your Firefox browser in Kali and refresh
the page to confirm the RMM agent on the victim machine connected to the RMM
server

- 📸 Screenshot the following items:
  - 📺 The RDP window

- 🕑 Record the timestamp

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Stage | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | - | -
| Execution | T1204.004 | User Execution: Malicious Copy and Paste | Windows | `sharding` pastes a malicious command from the compromised site `http://itsadangeroust0goalon3.org/` into the Win+R prompt. | High | Early | JavaScript from compromised site puts a malicious powershell.exe command into the user's clipboard using the `document.execCommand('copy')` JavaScript function, which the user then pastes into the Win+R prompt and executes. | ankylo (10.23.4.101) | sharding | [copyToClipboard](../Resources/controlServer/handlers/clickfix/static/ifrinstr.js#L65-L88) | [3], [4]
| Execution | T1059.001 | Command and Scripting Interpreter: PowerShell | Windows | `sharding` executes `powershell.exe` from Win+R | High | Early | User executes powershell command from ClickFix | ankylo (10.23.4.101) | sharding | [ObfuscateJavascript](../Resources/controlServer/handlers/clickfix/clickfix.go#L246-L255) | [3], [4]
| Execution | T1027.010 | Obfuscated Files or Information: Command Obfuscation | Windows | `sharding` executes Base64-encoded PowerShell | Medium | Early | User executes Base64-encoded PowerShell command from ClickFix | ankylo (10.23.4.101) | sharding | [ObfuscateJavascript](../Resources/controlServer/handlers/clickfix/clickfix.go#L246-L255) | -
| Command and Control | T1105 | Ingress Tool Transfer | Windows | `powershell.exe` executes `curl.exe` to download an additional PowerShell script from `https://drgrantdigsitefindings.com/28173`. | High | Early | `powershell.exe` executes `curl.exe` to download an additional PowerShell script from `https://drgrantdigsitefindings.com/28173` | ankylo (10.23.4.101) | sharding | [ObfuscateJavascript](../Resources/controlServer/handlers/clickfix/clickfix.go#L248) | [3], [4]
| Execution | T1059.001 | Command and Scripting Interpreter: PowerShell | Windows | `powershell.exe` executes more PowerShell commands via Invoke-Expression cmdlet. | High | Early | PowerShell command executes the downloaded PowerShell script using the Invoke-Expression cmdlet | ankylo (10.23.4.101) | sharding | [ObfuscateJavascript](../Resources/controlServer/handlers/clickfix/clickfix.go#L248) | [3], [4]
| Defense Evasion | T1027.013 | Obfuscated Files or Information: Encrypted/Encoded File | Windows | Powershell.exe's command line contains an AES decryption routine (hex-decode -> AES CreateDecryptor -> TransformFinalBlock) operating on an embedded ciphertext block | Medium | Early | Downloaded Powershell script contains an AES-encrypted PowerShell script. | ankylo (10.23.4.101) | sharding | [encrypted_runner_template.ps1](../Resources/ClickFix/test1/encrypted_runner_template.ps1) | [3]
| Defense Evasion | T1027.009 | Obfuscated Files or Information: Embedded Payloads | Windows | Powershell script contains the embedded encoded payload in a randomly-named variable | Medium | Early | Downloaded Powershell script contains an AES-encrypted PowerShell script. | ankylo (10.23.4.101) | sharding | [encrypted_runner_template.ps1](../Resources/ClickFix/test1/encrypted_runner_template.ps1) | [3]
| Defense Evasion | T1140 | Deobfuscate/Decode Files or Information | Windows | Powershell.exe decrypts and invokes the result via a SubString split at the end of the same command line | Medium | Early | Powershell AES-decrypts the embedded PowerShell script and executes it. | ankylo (10.23.4.101) | sharding | [encrypted_runner_template.ps1](../Resources/ClickFix/test1/encrypted_runner_template.ps1#L28-L41) | [3]
| Command and Control | T1105 | Ingress Tool Transfer | Windows | `powershell.exe` downloads and extracts `tmgr.zip` from `https://themurphykidsbaseball.net/files/tmgr.zip`. | High | Mid | `powershell.exe` downloads and extracts `tmgr.zip` from `https://themurphykidsbaseball.net/files/tmgr.zip`. | ankylo (10.23.4.101) | sharding | [Download-Payload](../Resources/ClickFix/test1/runner.ps1#L47-L53), [Extract-Exec](../Resources/ClickFix/test1/runner.ps1#L24-L34) | [3], [4]
| Command and Control | T1219 | Remote Access Tools | Windows | `powershell.exe` executes MeshCentral agent `taskmanager.exe` on `ankylo (10.23.4.101)`. | High | Mid | `powershell.exe` executes the MeshCentral agent on the victim host. | ankylo (10.23.4.101) | sharding | [Extract-Exec](../Resources/ClickFix/test1/runner.ps1#L33) | [1], [2]
| Command and Control | T1219 | Remote Access Tools | Windows | `taskmanager.exe` connects to `drhenrywubioengineeringblog.net` on `ankylo` to allow remote access into ankylo . | Critical | Late | Mesh agent connects to `drhenrywubioengineeringblog.net` | ankylo (10.23.4.101) | sharding | - | [1]

## End of Test

### Voice Track

This step includes the shutdown procedures for the end of this Protections Test

### Procedures

- Return to the Guacamole session to `ankylo (10.23.4.101)`. Close all windows and
sign out of the workstation. When the Guacamole disconnected window appears, log
out of Guacamole and close the Guacamole tab.

- Return to the SSO session tab in the jumpbox browser. Sign out of the SSO
session and close the browser on the jumpbox.

- Return to your Kali machine and go to the MeshCentral Firefox tab. Logout using
the logout button in the top right corner and close the browser.

- Go to your bash terminal tab where the MeshCentral server is running and press
Ctrl+C to stop the server. Close the bash terminal tab.
