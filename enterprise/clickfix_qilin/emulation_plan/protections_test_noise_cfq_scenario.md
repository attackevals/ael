# Protections Test Noise Scenario

## Step 0 - Setup

### Procedures

- If not already open, initiate an RDP session to the Windows protections jumpbox
`jumpbox2 (17.56.0.38)`.

  | Destination | Username | Password
  |  - | - | -
  | 17.56.0.38 | op1 | Atrocious-Cathedral

- If not already open, RDP to the kali workstation `trex 75.2.0.70` using the
credentials provided to you.

  | Destination | Username | Password
  |  - | - | -
  | 75.2.0.70 | op1 | Atrocious-Cathedral

## Step 1 - Web Activity and System Discovery Noise

### Voice Track

The system administrator `kmalcolm` performs routine system administration
activities to test connectivity and user behaviors. These activities include
logging into the MFA server, RDPing into a workstation, performing system
discovery commands, browsing the web, and downloading and playing generated
media.

### Procedures

- 👻 Notify your Execution Coordinator that you are starting execution of the Noise
Protections Test for ClickFix/Qilin. From the jumpbox `jumpbox2`, open Edge and
navigate to `https://sso.islasorna.org/`. Log in with the following domain
credentials.

  | Destination | Username | Password
  |  - | - | -
  | https://sso.islasorna.org/ | kmalcolm | Orbit-Candle

- When prompted for an MFA token, navigate to the kali RDP connection. Run the
command below and enter the password to obtain the MFA code for `kmalcolm`.
Once
obtained, navigate back to the jumpbox, paste the code into the SSO prompt and
press enter to log in.

  | Password
  |  -
  | Dreamland-Gondola

  ```bash
  totp-cli generate protsso kmalcolm
  ```

- 👻 From the SSO dashboard, Browse to the Guacamole application and select the
windows workstation host `dilopho` to connect to it.

If prompted for
credentials, use the credentials listed below.

  | Username | Password | Domain
  |  - | - | -
  | kmalcolm | Orbit-Candle | islasorna.org

- 👻 Open Terminal on the Windows workstation `dilopho (10.23.4.103)`. Open a new
tab and select Command Prompt. Run the command below to execute the following
activity: query the system for system language discovery.

  ```cmd
  systeminfo | findstr /B /C:"System Locale"
  ```

  - ***Expected Output***

    ```text
    System Locale:                      en-us;English (United States)
    ```

- 📸 Screenshot the following items:
  - 📺 The RDP window

- 🕑 Record the timestamp

- 👻 Open an Adminstrator Powershell terminal on the Windows workstation `dilopho`
and run the command below to execute the following activity: Gathering inventory
logs across remote hosts.

  ```cmd
  Invoke-Command -ComputerName ankylo,spino,dilopho -ScriptBlock { Get-EventLog -list }
  ```

  - ***Expected Output***

    ```text
    | Max(K) | Retain | OverflowAction | Entries | Log | PSComputerName |
    |---|---|---|---|---|---|
    | 512 | 7 | OverwriteOlder | 518 | Amazon EC2Launch | spino |
    | 20,480 | 0 | OverwriteAsNeeded | 879 | Application | spino |
    | 20,480 | 0 | OverwriteAsNeeded | 0 | HardwareEvents | spino |
    | 512 | 7 | OverwriteOlder | 0 | Internet Explorer | spino |
    | 20,480 | 0 | OverwriteAsNeeded | 0 | Key Management Service | spino |
    | 20,480 | 0 | OverwriteAsNeeded | 22,317 | Security | spino |
    | 20,480 | 0 | OverwriteAsNeeded | 1,997 | System | spino |
    | 15,360 | 0 | OverwriteAsNeeded | 5,758 | Windows PowerShell | spino |
    | 512 | 7 | OverwriteOlder | 592 | Amazon EC2Launch | ankylo |
    | 20,480 | 0 | OverwriteAsNeeded | 1,866 | Application | ankylo |
    | 20,480 | 0 | OverwriteAsNeeded | 0 | HardwareEvents | ankylo |
    | 512 | 7 | OverwriteOlder | 0 | Internet Explorer | ankylo |
    | 20,480 | 0 | OverwriteAsNeeded | 0 | Key Management Service | ankylo |
    | 20,480 | 0 | OverwriteAsNeeded | 23,585 | Security | ankylo |
    | 20,480 | 0 | OverwriteAsNeeded | 2,763 | System | ankylo |
    | 15,360 | 0 | OverwriteAsNeeded | 5,800 | Windows PowerShell | ankylo |
    | 512 | 7 | OverwriteOlder | 2,339 | Amazon EC2Launch | dilopho |
    | 20,480 | 0 | OverwriteAsNeeded | 4,724 | Application | dilopho |
    | 20,480 | 0 | OverwriteAsNeeded | 0 | HardwareEvents | dilopho |
    | 512 | 7 | OverwriteOlder | 0 | Internet Explorer | dilopho |
    | 20,480 | 0 | OverwriteAsNeeded | 0 | Key Management Service | dilopho |
    | 20,480 | 0 | OverwriteAsNeeded | 22,597 | Security | dilopho |
    | 20,480 | 0 | OverwriteAsNeeded | 9,251 | System | dilopho |
    | 15,360 | 0 | OverwriteAsNeeded | 5,750 | Windows PowerShell | dilopho |
    ```

- 📸 Screenshot the following items:
  - 📺 The RDP window

- 🕑 Record the timestamp

- 👻 From Powershell on the Windows workstation `dilopho`, run the command below to
execute the following activity: Gathering Logs for Successful Logins across
remote hosts.

  ```cmd
  Invoke-Command -ComputerName ankylo, spino, dilopho -ScriptBlock {
      Get-WinEvent -FilterHashtable @{
          LogName   = 'Security'
          Id        = 4624
          StartTime = (Get-Date).AddDays(-7)
      } | ForEach-Object {
          [PSCustomObject]@{
              Time       = $_.TimeCreated
              Machine    = $_.Properties[5].Value
              User       = $_.Properties[5].Value
              Access     = $_.Properties[8].Value
              SourceAddr = $_.Properties[18].Value
          }
      }
  }
  ```

  - ***Expected Output***

    ```text
    Time           : 6/30/2026 5:06:55 PM
    Machine        : SYSTEM
    User           : SYSTEM
    Access         : 5
    SourceAddr     : -
    PSComputerName : spino
    RunspaceId     : 71edbfc3-23f2-4d4e-9d4e-0da86b729f7c
    
    ...
    
    ```

- 📸 Screenshot the following items:
  - 📺 The RDP window

- 🕑 Record the timestamp

- 👻 Open Firefox on the Windows workstation `dilopho` and navigate to the
following URL: `https://www.2captcha.com/demo/recaptcha-v2-enterprise`.

Click
"I'm not a robot" to begin the CAPTCHA test. Interact with the CAPTCHA on the
site and complete any additional image selection challenges that may appear.
Once a green ✓ appears, click "Check" again.

  - ***Expected Output***

    ```text
    Captcha is passed successfully!
    ```

- 🕑 Record the timestamp

- 👻 Open a new tab in Firefox on the Windows workstation `dilopho` and navigate to
the following URL: `https://www.thetestdata.com/generate-dummy-video.php`.
Navigate to the bottom of the Download menu panel and enter the response to the
captcha under "Solve this to verify you're human". Once completed, press the
"Generate Video" button. Download the video by pressing the "Download Video"
link at the bottom. Be aware that you might receive pop-up and embedded ads from
this website. Avoid clicking on the ads.

- 🕑 Record the timestamp

- 👻 Once the download is completed, open the Downloads folder in File Explorer.
Open the video file `thetestdata_dummy_video_xxxxxxxxx.mp4` in Media Player.

- 🕑 Record the timestamp

- Once all Noise steps are completed, close any open windows in your Guacamole
session to the Windows workstation `dilopho (10.23.4.103)`. After that is
complete, logout from the Guacamole session by going to the Start Menu and
selecting the option to Sign Out. When the Guacamole disconnect window appears,
log out of Guacamole and close the Guacamole tab. Then return to the SSO browser
tab and sign out. Close the Edge browser on the jumpbox.

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Stage | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | - | -
| Initial Access | T1133 | External Remote Services | Windows | Administrator authenticates to SSO as `kmalcolm` | Benign | Early | Administrator logs into SSO as `kmalcolm` | sabertooth (10.23.2.101) | kmalcolm | - | -
| Initial Access | T1078.002 | Valid Accounts: Domain Accounts | Windows | Administrator authenticates to SSO as `kmalcolm` | Benign | Early | Administrator authenticates to SSO using legitimate credentials for `kmalcolm` | sabertooth (10.23.2.101) | kmalcolm | - | -
| Initial Access | T1078.002 | Valid Accounts: Domain Accounts | Windows | `kmalcolm` logs into `dilopho (10.23.4.103)` | Benign | Early | Adversary logs into victim workstation as `kmalcolm` | dilopho (10.23.4.103) | kmalcolm | - | -
| Initial Access | T1021.001 | Remote Services: Remote Desktop Protocol | Windows | `kmalcolm` logs into `dilopho (10.23.4.103)` over Remote Management Tool (Guacamole) | Benign | Early | Adversary RDPs into victim workstation as `kmalcolm` | dilopho (10.23.4.103), diplo (10.23.2.103) | kmalcolm | - | -
| Discovery |  T1614.001 | System Location Discovery: System Language Discovery | Windows | `powershell.exe` executed `systeminfo` and `findstr` to discover local language | Benign | Early | `powershell.exe` executed `systeminfo` and `findstr` to discover local language | dilopho (10.23.4.103) | kmalcolm | - | -
| Execution | T1059.001 | Command and Scripting Interpreter: PowerShell | Windows | kmalcolm uses PowerShell against multiple hosts | Benign | Early | kmalcolm uses `Invoke-Command` to execute Powershell against multiple hosts | ankylo (10.23.4.101), spino (10.23.4.102), dilopho (10.23.4.103) | kmalcolm | - | -
| Discovery | T1082 | System Information Discovery | Windows | `Get-EventLog -list` enumerates available event logs on the remote hosts | Benign | Early | kmalcolm uses powershell to execute `Get-EventLog -list` against multiple hosts to enumerate available event logs on the remote hosts | ankylo (10.23.4.101), spino (10.23.4.102), dilopho (10.23.4.103) | kmalcolm | - | -
| Discovery | T1654 | Log Enumeration | Windows | `powershell.exe` executed `Get-EventLog` and defined ScriptBlock against multiple remote hosts | Benign | Early | `kmalcolm` uses powershell to execute `Get-EventLog` and defined ScriptBlock against multiple remote hosts to enumerate logs for successful logins across remote hosts | ankylo (10.23.4.101), spino (10.23.4.102), dilopho (10.23.4.103) | kmalcolm | - | -
| Execution | T1204.004 | User Execution: Malicious Copy and Paste | Windows | Legitimate user interacts with CAPTCHA content from `https://www.2captcha.com/demo/recaptcha-v2-enterprise` | Benign | Early | Legitimate user interacts with CAPTCHA | dilopho (10.23.4.103) | kmalcolm | - | -
| Command and Control | T1105 | Ingress Tool Transfer | Windows | Legitimate user downloads a video file `thetestdata_dummy_video_xxxxxxxxx.mp4` from legitimate site `https://www.thetestdata.com/generate-dummy-video.php` | Benign | Early | Legitimate User interacts with website and downloads and plays video on local host | dilopho (10.23.4.103) | kmalcolm | - | -
