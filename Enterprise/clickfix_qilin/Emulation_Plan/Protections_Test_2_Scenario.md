# Protections Test 2 Scenario

[1]:https://www.fortinet.com/blog/threat-research/lumma-variant-on-youtube

[2]:https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/

[3]:https://outpost24.com/blog/lummac2-anti-sandbox-technique-trigonometry-human-detection/

[4]:https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf

[5]:https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/

[6]:https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/

## Setup

### Procedures

- ☣️ Initiate an RDP session to the Kali attack host `trex (75.2.0.70)` if one
does not already exist.

  | Destination | Username | Password
  |  - | - | -
  | 75.2.0.70 | op1 | Atrocious-Cathedral

- ☣️ If the C2 server is not currently running, open a new bash terminal and run
the following commands to start the simple file server and Lumma handlers.

  | Password
  |  -
  | Atrocious-Cathedral

  ```bash
  cd /opt/kalidev/clickfix_qilin/Resources/controlServer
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

## Step 1 - Initial Access

### Voice Track

The adversary RDPs into the victim workstation from attacker-controlled
infrastructure (through a proxy) using previously obtained credentials
(white-carded). Once on the victim workstation, the adversary transfers the
Lumma infostealer over the RDP connection and executes it. The infostealer
performs anti-sandbox checks before proceeding with its activity. (Note: initial
access skips SSO and Guacamole to keep this test Windows-only)

### Procedures

- ☣️ In Kali, open a new bash terminal and run the following commands to stage the
payload in a separate local directory and connect to the victim workstation over
xfreerdp through proxychains.

  ```bash
  mkdir /tmp/test2;
  cp /opt/kalidev/clickfix_qilin/Resources/payloads/limusaurus_evolved.exe /tmp/test2;
  proxychains4 -f /etc/proxy-prot-test-2.conf xfreerdp +clipboard /u:islasorna\\asidhu /p:"Tidepool-Starling" /v:10.23.4.102 /drive:X,/tmp/test2
  ```

- ☣️ In the xfreerdp session to the domain workstation `spino (10.23.4.102)`, open
file explorer, go to `This PC` on the left-hand side, then navigate to `X on
trex`. Drag `limusaurus_evolved.exe` to the desktop to copy it there.

- ☣️ Double click `limusaurus_evolved.exe` on the user's desktop to execute it.

- 🕑 Record the timestamp

- ☣️ Move the mouse in slow, smooth movements for multiple seconds at a time, and
periodically switch to the Kali C2 server to check for a Lumma infostealer
connection. If no connection appears, move the mouse on the victim workstation
again for several seconds and check again in order for the infostealer to move
past its anti-sandbox checks

- 📸 Screenshot the following items:
  - 📕 Adversary output

- 🕑 Record the timestamp

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Stage | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | - | -
| Initial Access | T1078.002 | Valid Accounts: Domain Accounts | Windows | `asidhu` logs into `spino (10.23.4.102)` | Critical | Early | Adversary logs into victim workstation as `asidhu` | spino (10.23.4.102) | asidhu | - | -
| Initial Access | T1021.001 | Remote Services: Remote Desktop Protocol | Windows | `asidhu` logs into `spino (10.23.4.102)` over RDP | Critical | Early | Adversary RDPs into victim workstation as `asidhu` | spino (10.23.4.102) | asidhu | - | -
| Command and Control | T1105 | Ingress Tool Transfer | Windows | `limusaurus_evolved.exe` is copied from `\\tsclient\X\limusaurus_evolved.exe` to `C:\Users\asidhu\Desktop\limusaurus_evolved.exe` | High | Early | Adversary ingresses `limusaurus_evolved.exe` to victim user workstation. | spino (10.23.4.102) | asidhu | - | -
| Defense Evasion | T1027.007 | Obfuscated Files or Information: Dynamic API Resolution | Windows | `limusaurus_evolved.exe` dynamically resolves API functions. | Medium | Early | Lumma dynamically resolves API functions | spino (10.23.4.102) | asidhu | [functions.cpp](../Resources/lumma/stealer/src/functions.cpp) | [4], [5]
| Defense Evasion | T1106 | Native API | Windows | `limusaurus_evolved.exe` uses Heaven's gate to execute API calls in 64-bit mode from a 32-bit process | Medium | Early | Lumma uses Heaven's gate to execute API calls in 64-bit mode from a 32-bit process | spino (10.23.4.102) | asidhu | [gatekeeper](../Resources/lumma/shellcode/src/gatekeeper), [FetchFunctions](../Resources/lumma/stealer/src/functions.cpp#L122-L193), [ZwWriteFile example invocation](../Resources/lumma/stealer/src/util.cpp#L18-L28) | [2], [4], [5]
| Defense Evasion | T1622 | Debugger Evasion | Windows | `limusaurus_evolved.exe` uses Heaven's gate to execute API calls in 64-bit mode from a 32-bit process | Medium | Early | Lumma uses Heaven's gate to execute API calls in 64-bit mode from a 32-bit process | spino (10.23.4.102) | asidhu | [gatekeeper](../Resources/lumma/shellcode/src/gatekeeper), [FetchFunctions](../Resources/lumma/stealer/src/functions.cpp#L122-L193), [ZwWriteFile example invocation](../Resources/lumma/stealer/src/util.cpp#L18-L28) | [2], [4], [5]

## Step 2 - Credential Access & Exfiltration

### Voice Track

After the anti-sandbox check passes, the infostealer connects to its C2 server
at `https://nedrysprogrammerguide.com/api` to retrieve its configuration file
and then proceeds to collect files of interest, Chrome browser credentials, and
other Chrome data. Collected files are compressed into zip archives and
exfiltrated via HTTPS POST requests to the C2 server.

### Procedures

- ☣️ Wait for the infostealer to perform its tasks. In the Kali C2 server output
for the Lumma handler, confirm that the collected files and browser data
zip archives (`Chrome.zip` and `ImportantFiles_Desktop.zip`) are successfully
exfiltrated.

- 📸 Screenshot the following items:
  - 📕 Adversary output

- ☣️ Open a new bash terminal tab in Kali and run the following commands to verify
that the browser files were successfully exfiltrated. Ensure `Cookies`,
`History`, `Login Data`, and `db.bin` are included in the output.

  | Password
  |  -
  | Atrocious-Cathedral

  ```bash
  cd /opt/kalidev/clickfix_qilin/Resources/controlServer/files
  sudo unzip Chrome.zip -d chrome
  ls -al chrome/
  ```

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Stage | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | - | -
| Command and Control | T1071.001 | Application Layer Protocol: Web Protocols | Windows | `limusaurus_evolved.exe` resolves `https://nedrysprogrammerguide.com/api` and sends an HTTPS POST request to `27.45.54.133:443`. | High | Mid | Lumma downloads configuration file over HTTPS from `https://nedrysprogrammerguide.com/api`. | spino (10.23.4.102) | asidhu | [PerformHttpPost](../Resources/lumma/stealer/src/comms.cpp#L20-L167) | [1], [2], [4], [5]
| Command and Control | T1573.002 | Encrypted Channel: Asymmetric Cryptography | Windows | `limusaurus_evolved.exe` communicates with `nedrysprogrammerguide.com` (`27.45.54.133:443`) over HTTPS | Medium | Mid | Lumma communicates with `https://nedrysprogrammerguide.com/api` over HTTPS. | spino (10.23.4.102) | asidhu | [PerformHttpPost](../Resources/lumma/stealer/src/comms.cpp#L46) | [1], [2]
| Defense Evasion | T1140 | Deobfuscate/Decode Files or Information | Windows | `limusaurus_evolved.exe` base64-decodes downloaded configuration. | Medium | Mid | Lumma base64-decodes configuration | spino (10.23.4.102) | asidhu | [FetchConfig](../Resources/lumma/stealer/src/config.cpp#L497-L505), [PI_Base64DecodeInPlace](../Resources/lumma/stealer/src/pi_base64.cpp#L82-L163) | [3], [6]
| Defense Evasion | T1140 | Deobfuscate/Decode Files or Information | Windows | `limusaurus_evolved.exe` XOR-decrypts downloaded configuration. | Medium | Mid | Lumma XOR-decrypts configuration | spino (10.23.4.102) | asidhu | [FetchConfig](../Resources/lumma/stealer/src/config.cpp#L507-L513), [XorInPlace](../Resources/lumma/stealer/src/xor.cpp#L7-L26) | [3], [6]
| Discovery | T1083 | File and Directory Discovery | Windows | `limusaurus_evolved.exe` iterates over various directories to search for files of interest | Low | Mid | Lumma iterates over various directories to search for files of interest | spino (10.23.4.102) | asidhu | [SearchAndCollect](../Resources/lumma/stealer/src/stealer.cpp#L40-L300), [PerformCollection](../Resources/lumma/stealer/src/stealer.cpp#L929-L1013) | [2], [5]
| Collection | T1119 | Automated Collection | Windows | `limusaurus_evolved.exe` iterates over various directories to collect files of interest | High | Mid | Lumma iterates over various directories to collect files of interest | spino (10.23.4.102) | asidhu | [SearchAndCollect](../Resources/lumma/stealer/src/stealer.cpp#L40-L300), [PerformCollection](../Resources/lumma/stealer/src/stealer.cpp#L929-L1013) | [2], [5], [6]
| Collection | T1005 | Data from Local System | Windows | `limusaurus_evolved.exe` iterates over various directories to collect files of interest | High | Mid | Lumma iterates over various directories to collect files of interest | spino (10.23.4.102) | asidhu | [SearchAndCollect](../Resources/lumma/stealer/src/stealer.cpp#L40-L300), [PerformCollection](../Resources/lumma/stealer/src/stealer.cpp#L929-L1013) | [2], [5], [6]
| Credential Access | T1552.001 | Unsecured Credentials: Credentials In Files | Windows | `limusaurus_evolved.exe` searches for files in `%userprofile%` whose names contain words like `pass`, `ledger`, or `wallet` | Critical | Late | Lumma searches for files in `%userprofile%` whose names contain words like `pass`, `ledger`, or `wallet` | spino (10.23.4.102) | asidhu | [SearchAndCollect](../Resources/lumma/stealer/src/stealer.cpp#L40-L300), [Infostealer Config](../Resources/controlServer/handlers/lumma/configs/muldoonlives.json#L262-L278) | [2], [5], [6]
| Credential Access | T1555.003 | Credentials from Password Stores: Credentials from Web Browsers | Windows | `limusaurus_evolved.exe` collects the `Login Data` file from the user's Chrome directory | Critical | Late | Lumma collects Chrome credential file. | spino (10.23.4.102) | asidhu | [StealFromChromeBasedBrowser](../Resources/lumma/stealer/src/stealer.cpp#L861-L927) | [2], [4], [5], [6]
| Credential Access | T1539 | Steal Web Session Cookie | Windows | `limusaurus_evolved.exe` collects the `Cookies` file from the user's Chrome directory | Critical | Late | Lumma collects the Chrome cookies database file | spino (10.23.4.102) | asidhu | [StealFromChromeBasedBrowser](../Resources/lumma/stealer/src/stealer.cpp#L861-L927) | [2], [4], [5], [6]

## End of Test

### Voice Track

This step includes the shutdown procedures for the end of this Protections Test

### Procedures

- Return to the xfreerdp session to `spino (10.23.4.102)` in Kali. Close all
windows and sign out.

- In a Kali bash terminal, run the following command to delete the temp payloads
directory

  ```bash
  rm -rf /tmp/test2
  ```
