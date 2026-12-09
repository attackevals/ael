# LUMMA INFOSTEALER

This infostealer emulates Lumma, and the project consists of a loader (NSIS installer and AutoIt compiled script) and the core infostealer written in C/C++ and ASM. Both the loader and core infostealer leverage shellcode components, which are also implemented in this project. Note that the loader components are 64-bit, while the infostealer itself is 32-bit.

The core infostealer binary can be run directly as a standalone executable binary (as is done in the Protections scenario) or through process hollowing against a 32-bit target process (detections scenario). The infostealer has been designed with size considerations in mind to maximize the number of available target processes for process hollowing, since the process hollowing payload must be smaller than the target process. Currently, the release mode of the infostealer binary weighs around 148KB for detections and 158KB for the protections variant.

## Installer and Loader
The installation/load chain for Lumma consists of the following components<sup>[1](https://unit42.paloaltonetworks.com/preventing-clickfix-attack-vector/),[2](https://www.netskope.com/blog/beyond-signatures-detecting-lumma-stealer-with-an-ml-powered-sandbox),[3](https://www.bitdefender.com/en-us/blog/labs/lummastealer-second-life-castleloader),[5](https://www.joesandbox.com/analysis/1599251/0/html)</sup>
:
- An [NSIS installer](./tools/installer/nsis/installer.nsi) that drops files and executes a [batch script](./tools/installer/nsis/loader.bat.in)
- The [batch script](./tools/installer/nsis/loader.bat.in) rebuilds and executes the [AutoIt components](./tools/installer/autoit/loader.au3.in) for Lumma
- Legitimate AutoIt executor binary that is rebuilt and executed by the batch script
- Malicious compiled [AutoIt loader script](./tools/installer/autoit/loader.au3.in) that is rebuilt and executed by the batch script. This script will ultimately load Lumma by performing process hollowing on a target 32-bit `C:\Windows\Syswow64\certutil.exe` process.<sup>[8](https://github.com/PaloAltoNetworks/Unit42-timely-threat-intel/blob/main/2025-05-19-IOCs-for-CypherIT-and-AutoIt-used-in-distribution-of-Lumma-Stealer.txt)</sup>

The NSIS installer `PartyStopped.exe` will drop the following files on execution:<sup>[1](https://unit42.paloaltonetworks.com/preventing-clickfix-attack-vector/),[2](https://www.netskope.com/blog/beyond-signatures-detecting-lumma-stealer-with-an-ml-powered-sandbox)</sup>
- `truck.pst` - the [batch script](./tools/installer/nsis/loader.bat.in) that will perform additional loading activity
- `plane.pst` - CAB archive containing the legitimate AutoIt executor binary chunks
- Additional `.pst` files contaning chunks of the malicious [AutoIt loader script](./tools/installer/autoit/loader.au3.in):
    - `Binder.pst`, `Cheese.pst`, `Creates.pst`, `Jogging.pst`, `March.pst`, `Oregano.pst`, `Polo.pst`

After dropping its files, the installer will then execute the following command to execute the batch script:<sup>[2](https://www.netskope.com/blog/beyond-signatures-detecting-lumma-stealer-with-an-ml-powered-sandbox),[6](https://blog.qualys.com/vulnerabilities-threat-research/2024/10/20/unmasking-lumma-stealer-analyzing-deceptive-tactics-with-fake-captcha),[7](https://www.genians.co.kr/en/blog/threat_intelligence/lumma-infostealer)</sup>
    - `cmd.exe /c "cmd < truck.pst"`

The batch script performs the following:<sup>[1](https://unit42.paloaltonetworks.com/preventing-clickfix-attack-vector),[2](https://www.netskope.com/blog/beyond-signatures-detecting-lumma-stealer-with-an-ml-powered-sandbox),[5](https://www.joesandbox.com/analysis/1599251/0/html),[6](https://blog.qualys.com/vulnerabilities-threat-research/2024/10/20/unmasking-lumma-stealer-analyzing-deceptive-tactics-with-fake-captcha),[7](https://www.genians.co.kr/en/blog/threat_intelligence/lumma-infostealer)</sup>
- Uses the `tasklist`command to look for services related to security products.
    ```text
    tasklist | findstr /I "wrsa opssvc"
    tasklist | findstr "AvastUI SophosHealth ekrn bdservicehost nsWscSvc AVGUI"
    ```
- Delays executing by repeatedly pinging localhost 203 times.
- Creates the `38190769` subdirectory for staging AutoIt components.
    ```text
    set /a concerts=38190769
    md %concerts%
    ```
- Extracts the CAB file to prepare for rebuilding the AutoIt executor.
    ```text
    extrac32 /Y /E plane.pst *.*
    ```
- Rebuilds the AutoIt executor `images.com` from the chunk files
    ```text
    set /p ="MZ" > %concerts%\images.com <nul
    findstr /V "Tx" Pepper >> %concerts%\images.com
    copy /b /y %concerts%\images.com + Knitting + Financial + Exposed + Medicine + Gain + Action + Capture + Falange + Tooling %concerts%\images.com
    ```
- Rebuilds the malicious AutoIt loader script (`L`) from chunk files
    ```text
    cd %concerts%
    copy /b /y ..\Creates.pst + ..\Jogging.pst + ..\March.pst + ..\Oregano.pst + ..\Cheese.pst + ..\Binder.pst + ..\Polo.pst L
    ```
- Executes the rebuilt AutoIt script:
    ```text
    start images.com L
    ```
- Performs a decoy delay to keep the batch script running while the AutoIt script continues
    ```text
    choice /d y /t 250
    ```

The [batch script template](./tools/installer/nsis/loader.bat.in) is obfuscated by the [packager.ps1 PowerShell script](./tools/installer/nsis/packager.ps1) during the [CMake build workflow](./tools/installer/CMakeLists.txt#L38) for the infostealer. This will replace placeholder variables with randomized names to ensure a unique script is created each time.

The AutoIt script chunk files are also created by the [packager.ps1 PowerShell script](./tools/installer/nsis/packager.ps1) during the CMake build workflow since the AutoIt script is compiled from a template that is filled in with the loader shellcode and infostealer payload. Thus, any changes to the shellcode or payload will require recompiling the AutoIt script and re-chunking it out.

The component tree for the installer looks like the following:
```
PartyStopped.exe (NSIS installer)
├─ truck.pst     (loader batch script)
├─ Binder.pst    (AutoIt loader script chunk)
├─ Cheese.pst    (AutoIt loader script chunk)
├─ Creates.pst   (AutoIt loader script chunk)
├─ Jogging.pst   (AutoIt loader script chunk)
├─ March.pst     (AutoIt loader script chunk)
├─ Oregano.ps    (AutoIt loader script chunk)
├─ Polo.pst      (AutoIt loader script chunk)
├─ plane.pst     (CAB archive containing chunks of the AutoIt executor binary "images.com")
│  ├─ Action
│  ├─ Capture
│  ├─ Exposed
│  ├─ Falange
│  ├─ Financial
│  ├─ Gain
│  ├─ Knitting
│  ├─ Medicine
│  ├─ Pepper
│  ├─ Tooling
```

Once the malicious AutoIt loader script is rebuilt, the component tree looks like the following:
```
L (compiled AutoIt loader script)
├─ embedded loader shellcode for process hollowing
├─ embedded infostealer binary (compressed and encrypted)
```

### AutoIt Script
The AutoIt loader script contains an embedded RC4-encrypted and LZNT1-compressed PE payload and embedded shellcode. Once executed by the batch script, the AutoIt script executes its embedded shellcode that does the following:<sup>[3](https://www.bitdefender.com/en-us/blog/labs/lummastealer-second-life-castleloader),[7](https://www.genians.co.kr/en/blog/threat_intelligence/lumma-infostealer),[8](https://github.com/PaloAltoNetworks/Unit42-timely-threat-intel/blob/main/2025-05-19-IOCs-for-CypherIT-and-AutoIt-used-in-distribution-of-Lumma-Stealer.txt),[9](https://www.crowdstrike.com/en-us/blog/lumma-stealer-with-cypherit-phishing-lure/),[10](https://research.checkpoint.com/2019/decypherit-all-eggs-in-one-basket/),[17](https://security.googlecloudcommunity.com/community-blog-42/finding-malware-unveiling-lummac-v2-with-google-security-operations-part-1-3976)</sup> 
- dynamically resolve required Windows APIs<sup>[11](https://www.zscaler.com/blogs/security-research/frenchy-shellcode-wild)</sup>
- RC4-decrypt the compressed payload using the 32-byte key `1a79c143d0ee3696cec4b18af8af8a4fd798bd29fba70a390d5fc6bbf23b0b9d`
- LZNT1-decompress the embedded PE payload for process hollowing using the `RtlDecompressFragment` API call
- perform process hollowing to execute the final Lumma infostealer payload. 
    - The target process is 32-bit `C:\Windows\Syswow64\certutil.exe`.

## Infostealer
The infostealer, built as a 32-bit PE, provides the following main features:
- Dynamic API resolution<sup>[14](https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/),[16](https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf)</sup>
- Using Heaven's Gate to invoke 64-bit code in a 32-bit process and execute syscalls<sup>[13](https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/),[14](https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/),[16](https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf)</sup>
- Encrypted logging for troubleshooting and debugging
- Anti-sandbox checks that wait for human-like mouse movements before proceeding<sup>[12](https://outpost24.com/blog/lummac2-anti-sandbox-technique-trigonometry-human-detection/)</sup>
- C2 communications for downloading configurations and exfiltrating files via HTTP(S) POST requests<sup>[13](https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/),[14](https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/),[16](https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf),[18](https://www.fortinet.com/blog/threat-research/lumma-variant-on-youtube),[19](https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/)</sup>
- Searching for and stealing files of interest based on keywords with or without wildcards<sup>[13](https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/),[14](https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/),[19](https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/)</sup>
- Searching for and stealing sensitive browser information (Firefox for the detections scenario, Chrome for the protections scenario)<sup>[13](https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/),[14](https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/),[16](https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf),[19](https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/)</sup>
- Target files are copied into staging directories, which are then compressed into zip archives and exfiltrated to the C2 server<sup>[14](https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/),[16](https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf),[18](https://www.fortinet.com/blog/threat-research/lumma-variant-on-youtube),[19](https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/)</sup>

### Execution Flow
The main infostealer component first resolves all API functions required for its core behaviors<sup>[14](https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/),[16](https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf)</sup>. Any Zw* functions from `ntdll.dll` are resolved via Heaven's Gate for syscall execution using 64-bit code in a 32-bit process.<sup>[13](https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/),[14](https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/),[16](https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf)</sup>. For non-syscalls, the infostealer dynamically resolves API functions by loading additional modules (besides `ntdll` and `kernel32`) using `LoadLibraryW` (dynamically resolved from the process' kernel32 module) and by then iterating through the module to grab the required functions based on FNV-1A hash matching.<sup>[20](https://spycloud.com/blog/lummac2-malware-stealthier-capabilities/)</sup>

After resolving required functions and setting up encrypted logging, the infostealer will perform a series of mouse movement checks as an anti-sandbox mechanism:<sup>[12](https://outpost24.com/blog/lummac2-anti-sandbox-technique-trigonometry-human-detection/)</sup>
- Wait in 300ms intervals until the mouse position changes.
- Once the mouse position changes, it grabs the next 5 mouse positions in 50ms intervals (200ms for the protections variant)
    - A longer interval is used in protections to account for lag and delays in the proxychained Guacamole RDP sessions that could cause mouse positions to not be registered quickly enough.
- In order to pass the check, each of those mouse positions must be different from the previous one, and any movement from one mouse position to the next must not be more than 45 degrees off from the previous movement.
    - This check aims to filter for realistic human mouse movement rather than jittery/random/static mouse movement in sandbox environments.

After passing the anti-sandbox checks, the infostealer will send an HTTP(S) POST request to the C2 server to request configuration data, which ultimately determines what information to collect and exfiltrate.<sup>[13](https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/),[14](https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/),[15](https://www.trendmicro.com/en_us/research/25/k/lumma-stealer-browser-fingerprinting.html)</sup>

The configuration is an XOR-encrypted and base64-encoded JSON blob, which the infostealer then decodes and decrypts before parsing it.

Once the infostealer loads its configuration, it proceeds to do the following for each infostealing task:<sup>[13](https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/),[14](https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/),[16](https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf),[19](https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/
)</sup>
- Check that the target search path exists on disk and is a directory. If it doesn't, skip to the next task
- Create the required staging directory
- If the search type is for files using keywords, iterate through the target directory up to the desired recursion level and copy all matching files to the staging directory
- If the search type is for stealing browser information, iterate through the target browser directory and only copy certain browser-specific files to the staging directory:
    - For FireFox-based browsers, the infostealer will grab:
        - `key4.db` (password key)
        - `logins.json` (passwords)
        - `cert9.db` (certificates)
        - `formhistory.sqlite` (autocomplete history)
        - `cookies.sqlite` (cookies)
        - `places.sqlite` (browsing history)
    - For Chrome-based browsers, the infostealer will grab:
        - `Login Data` (passwords)
        - `Web Data` (form history)
        - `Cookies` (cookies)
        - `History` (browsing history)
        - The infostealer will also read the `Local State` Chrome file to extract, decode, and decrypt the Chrome encryption key using the `CryptStringToBinaryA` and `CryptUnprotectData` API calls. The key is saved to `db.bin` in the staging directory for collected Chrome files. 
- If any files are copied to the staging directory, compress it into a zip archive
- Exfiltrate the zip archive via HTTP(S) POST requests in 20MB chunks
- Delete the staging directory and zip archives

### C2 Communications
All C2 comms consist of HTTP POST requests sent to the C2 server at the `/api` endpoint.
URL-encoded parameters are sent in the POST body to indicate the type of request:<sup>[13](https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/),[14](https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/),[15](https://www.trendmicro.com/en_us/research/25/k/lumma-stealer-browser-fingerprinting.html)</sup>
- `uid`: represents the client/operator (user) ID for the infostealer session.
- `pid`: (optional) used when exfiltrating data to identify the data source. A value of 1 means that the data comes from the main Lumma process.
- `cid`: (optional) identifies additional features for the existing infostealer session 

Configuration requests will contain only the `uid` and `cid` fields:
```
uid=<uid_value>&cid=[<cid_value>]
```

To perform HTTP functionality, Lumma leverages the WinHTTP APIs.<sup>[15](https://www.trendmicro.com/en_us/research/25/k/lumma-stealer-browser-fingerprinting.html),[16](https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf)</sup>
- WinHttpOpen
- WinHttpConnect
- WinHttpOpenRequest
- WinHttpAddRequestHeaders
- WinHttpSendRequest
- WinHttpReceiveResponse
- WinHttpCloseHandle
- WinHttpQueryDataAvailable
- WinHttpReadData
- WinHttpQueryHeaders
- WinHttpQueryOption
- WinHttpSetOption

To disable HTTPS and strictly use HTTP comms, adjust the `HTTPS_ENABLED` CMake target compile definition for the [detections](./stealer/src/CMakeLists.txt#L54) or [protections](./stealer/src/CMakeLists.txt#L41) target.

To set the C2 server domain/IP and port, adjust the `SERVER` and `PORT` CMake target compile definitions for the [detections](./stealer/src/CMakeLists.txt#L52-L53) or [protections](./stealer/src/CMakeLists.txt#L39-L40) target.

### Configuration JSON
The configuration JSON files used in the scenarios are located in the corresponding C2 handler's [config directory](https://github.com/attackevals/evalsC2server/tree/main/handlers/lumma/configs). The JSON schema is as follows:<sup>[14](https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/)</sup>
- `v`: int representing the config version. Set to `4`
- `ex`: JSON list of dictionaries representing individual search+exfil tasks. The dictionary fields are described below:
    - `t`: int representing task type. `0` indicates keyword-based file searching, and `2` indicates browser info stealing.
    - `p`: string representing the search directory. Any environment variables will be expanded at run-time. Examples: `%appdata%\Ethereum`, `%appdata%\Mozilla\Firefox\Profiles`
    - `m`: list of strings representing file search terms. Accepts wildcards. Examples search terms: `she.*.sqlite`, `data.json`, `*.conf`
    - `z`: string representing the staging directory to create for the task. Examples: `Wallets\Ethereum`, `Applications\Azure`
    - `d`: int representing max recursion depth during search directory traversal. `0` means no recursion.
    - `fs`: int representing max size, in bytes, of files to collect and exfiltrate. Example: `20971520`

## Logging
The NSIS installer will log basic debugging information to the `captchalogs.txt` file in the current working directory.

The Lumma infostealer will log to a hidden file on disk. The log file path can be specified at CMake build-time using the `STEALER_LOG_FILE` compile-time definition.
- For the detections scenario, the log file is located at `C:\Users\Public\limusaurus.log`, and the log file path can be adjusted by editing the `STEALER_LOG_FILE` [target compile definition](./stealer/src/CMakeLists.txt#L51) in `CMakeLists.txt`
- For the protections scenario, the log file is located at `C:\Users\Public\limuevolved.log` and the log file path can be adjusted by editing the `STEALER_LOG_FILE` [target compile definition](./stealer/src/CMakeLists.txt#L38) in `CMakeLists.txt`

Log messages are encrypted by default using AES-256-CTR and then base64-encoded.
The encryption key used is: `dd64de116d6b8bd62a433ad936a90341783d170e4f30b383f897a7070acb5e12`, and a randomly generated 16-byte IV is prepended to each ciphertext prior to base64 encoding.

To decrypt the logs, use the log decryptor Python utility:
```bash
python3 aes_base64_log_decryptor.py -i /path/to/log -o /path/to/output --aes-256-ctr -k dd64de116d6b8bd62a433ad936a90341783d170e4f30b383f897a7070acb5e12 
```

To disable encrypted logging, adjust the `ENCRYPTED_LOGGING` CMake target compile definition for the [detections](./stealer/src/CMakeLists.txt#L55) or [protections](./stealer/src/CMakeLists.txt#L42) log file.

## Build
All components can be built in Debug or Release mode using the included `CMakePreset.json` configurations.

### Dependencies
- `CMake` version `3.26`
- `CMakePresets.json` version `6` support (Visual Studio 17.7)
- `Aut2Exe_x64.exe` from [AutoIt](https://www.autoitscript.com/autoit3/docs/intro/compiler.htm)
    - Required to compile the malicious AutoIt loader script
    - Automatically handled during CMake workflow
- `makensis.exe` from [NullSoft NSIS](https://nsis.sourceforge.io/Docs/Chapter3.html)
    - Required to build the NSIS installer
    - Automatically handled during CMake workflow

### Third-Party Libraries
The project leverages the following third party libraries/projects:
- [assemblyline](https://github.com/robleh/assemblyline)
- [NSIS (Nullsoft Scriptable Install System)](https://sourceforge.net/projects/nsis/files/NSIS%203/3.11/nsis-3.11.zip/download)
- [AutoIt](https://www.autoitscript.com/files/autoit3/autoit-v3.zip)
- [Portable zip library for C](https://github.com/kuba--/zip/tree/6a528ebe5933a24d9c8090a8ab2a5ff8ac683e29)
    - Further modified to remove unused functionality and use Heaven's Gate syscalls where possible

These projects are pulled down and built automatically as part of the build process.

### Quickstart

#### Command Line
Build both Debug and Release configurations of the component on a Windows machine. 

```PowerShell
cd Resources\lumma
cmake.exe --workflow --preset cicd-debug
cmake.exe --workflow --preset cicd-release
```

For simplicity, all of the generated artifacts can be bundled into the
top-level `install/` directory using the CMake installation facility.

```PowerShell
cmake.exe --install ./build --config release
cmake.exe --install ./build --config debug
```

## Developer Notes
To keep the infostealer binary relatively small, the use of third-party libraries and even certain standard libraries (e.g. `std::vector`, `std::string`) was minimized, which required implementing certain utilities directly in source, such as JSON parsing, encryption and encoding routines, and zip archive functionality.

The following table describes the project files and their purposes:
<details>
  <summary>:link: Click to expand project structure table</summary>

  | File/Directory | Description |
  | -------- | ------- |
  | `cmake/HostTools.cmake` | Defines third-party tools used in the infostealer build, such as NSIS and AutoIt |
  | `shellcode/` | Contains CMake configurations and source code for shellcode components used by the infostealer and loader |
  | `shellcode/include/gatekeeper/` | Contains header files for the infostealer's Heaven's Gate implementation |
  | `shellcode/src/gatekeeper/` | Implements Heaven's Gate for the infostealer |
  | `shellcode/src/loader/` | Implements the loader shellcode |
  | `shellcode/src/loader/definitions.hpp` | Defines structures and types used by the loader shellcode |
  | `shellcode/src/loader/entry.cpp` | Implements core loader shellcode functionality for process hollowing |
  | `shellcode/src/loader/loadershellcode.hpp` | Defines additional types for the loader shellcode |
  | `shellcode/src/loader/payload.hpp.in` | Template header file that will be populated with the message box test payload for testing process hollowing |
  | `shellcode/src/loader/rc4.cpp` | Implements position-independent RC4 encryption |
  | `shellcode/src/loader/rc4.hpp` | Defines position-independent RC4 encryption |
  | `shellcode/src/loader/rc4_test.cpp` | Unit tests for position-independent RC4 encryption |
  | `shellcode/src/loader/util.cpp` | Implements position-independent loader shellcode utilities |
  | `shellcode/src/loader/util.hpp` | Defines position-independent loader shellcode utilities |
  | `shellcode/src/loader/util_test.cpp` | Unit tests for position-independent loader shellcode utilities |
  | `shellcode/tests/` | Defines test harness for the loader shellcode |
  | `shellcode/tools/` | Provides tools used by the CMake workflow to package payloads and populate header file templates |
  | `stealer/` | Contains CMake configurations and source code for the core infostealer |
  | `stealer/src/gatekeeper/syscall_test.cpp` | Unit tests for Heaven's Gate syscalls |
  | `stealer/src/zip/` | Contains a modified zip library for managing zip archives |
  | `stealer/src/cleanup.cpp` | Implements cleanup routines for the infostealer |
  | `stealer/src/cleanup.hpp` | Defines cleanup routines for the infostealer |
  | `stealer/src/cleanup_test.cpp` | Unit tests for cleanup routines |
  | `stealer/src/comms.cpp` | Implements HTTP(S) C2 communications for the infostealer |
  | `stealer/src/comms.hpp` | Defines HTTP(S) C2 communications for the infostealer |
  | `stealer/src/config.cpp` | Implements config handling for the infostealer |
  | `stealer/src/config.hpp` | Defines config handling for the infostealer |
  | `stealer/src/config_test.cpp` | Unit tests for config handling |
  | `stealer/src/functions.cpp` | Implements dynamic API resolution for the infostealer |
  | `stealer/src/functions.hpp` | Defines dynamic API resolution for the infostealer |
  | `stealer/src/logger.cpp` | Implements encrypted logging for the infostealer |
  | `stealer/src/logger.hpp` | Defines encrypted logging for the infostealer |
  | `stealer/src/logger_test.cpp` | Unit tests for encrypted logging |
  | `stealer/src/main.cpp` | Implements main logic for the infostealer |
  | `stealer/src/pi_aes_ctr.cpp` | Implements position-independent AES CTR mode encryption for the infostealer |
  | `stealer/src/pi_aes_ctr.hpp` | Defines position-independent AES CTR mode encryption for the infostealer |
  | `stealer/src/pi_aes_ctr_test.cpp` | Unit tests for position-independent AES CTR mode encryption |
  | `stealer/src/pi_base64.cpp` | Implements position-independent base64 encoding for the infostealer |
  | `stealer/src/pi_base64.hpp` | Defines position-independent base64 encoding for the infostealer |
  | `stealer/src/pi_base64_test.cpp` | Unit tests for position-independent base64 encoding |
  | `stealer/src/sandbox.cpp` | Implements mouse-based anti-sandbox checks for the infostealer |
  | `stealer/src/sandbox.hpp` | Defines mouse-based anti-sandbox checks for the infostealer |
  | `stealer/src/sandbox_test.cpp` | Unit tests for mouse-based anti-sandbox checks |
  | `stealer/src/stealer.cpp` | Implements file system iteration and file stealing for the infostealer |
  | `stealer/src/stealer.hpp` | Defines file system iteration and file stealing for the infostealer |
  | `stealer/src/stealer_test.cpp` | Unit tests for core file stealing |
  | `stealer/src/util.cpp` | Implements various infostealer utilities |
  | `stealer/src/util.hpp` | Defines various infostealer utilities |
  | `stealer/src/util_test.cpp` | Unit tests for infostealer utilities |
  | `stealer/src/xor.cpp` | Implements XOR encryption |
  | `stealer/src/xor.hpp` | Defines XOR encryption |
  | `stealer/src/xor_obfuscation.hpp` | Defines XOR-encryption for strings at compile-time and decryption at run-time |
  | `stealer/src/xor_test.cpp` | Unit tests for XOR encryption |
  | `stealer/tests/` | Defines test harness for the core infostealer |
  | `tools/installer/` | Implements the AutoIt and NSIS components for the loader chain |
  | `tools/installer/messagebox32.exe` | 32-bit payload used for testing the loader chain. Simply opens a message box. |
  | `tools/installer/autoit/loaderau3.in` | AutoIt script that will be compiled for the loader chain and is used to run the loader shellcode |
  | `tools/installer/nsis/installer.nsi` | NSIS installer script that defines the malicious infostealer installer components and will be compiled into the installer binary |
  | `tools/installer/nsis/loader.bat.in` | Loader batch script template that will be obfuscated during the CMake build and is executed by the infostealer installer binary |
  | `tools/installer/nsis/packager.ps1` | Auxiliary PowerShell script that is used in the CMake build to package installer components and obfuscate the loader batch script |
  | `CMakeLists.txt` | Top-level CMakeLists file that allows toggling different high-level build options |
  | `CMakePresets.json` | Sets CMake presets for the project |
  

</details>

## CTI
1. https://unit42.paloaltonetworks.com/preventing-clickfix-attack-vector/
2. https://www.netskope.com/blog/beyond-signatures-detecting-lumma-stealer-with-an-ml-powered-sandbox
3. https://www.bitdefender.com/en-us/blog/labs/lummastealer-second-life-castleloader
4. https://www.cybereason.com/blog/threat-analysis-lummastealer-2.0
5. https://www.joesandbox.com/analysis/1599251/0/html
6. https://blog.qualys.com/vulnerabilities-threat-research/2024/10/20/unmasking-lumma-stealer-analyzing-deceptive-tactics-with-fake-captcha
7. https://www.genians.co.kr/en/blog/threat_intelligence/lumma-infostealer
8. https://github.com/PaloAltoNetworks/Unit42-timely-threat-intel/blob/main/2025-05-19-IOCs-for-CypherIT-and-AutoIt-used-in-distribution-of-Lumma-Stealer.txt
9. https://www.crowdstrike.com/en-us/blog/lumma-stealer-with-cypherit-phishing-lure/
10. https://research.checkpoint.com/2019/decypherit-all-eggs-in-one-basket/
11. https://www.zscaler.com/blogs/security-research/frenchy-shellcode-wild
12. https://outpost24.com/blog/lummac2-anti-sandbox-technique-trigonometry-human-detection/
13. https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/
14. https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/
15. https://www.trendmicro.com/en_us/research/25/k/lumma-stealer-browser-fingerprinting.html
16. https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf
17. https://security.googlecloudcommunity.com/community-blog-42/finding-malware-unveiling-lummac-v2-with-google-security-operations-part-1-3976
18. https://www.fortinet.com/blog/threat-research/lumma-variant-on-youtube
19. https://www.welivesecurity.com/en/eset-research/eset-takes-part-global-operation-disrupt-lumma-stealer/
20. https://spycloud.com/blog/lummac2-malware-stealthier-capabilities/
