# Protections Test 5 Scenario

[1]:https://www.crowdstrike.com/en-us/blog/warp-panda-cloud-threats/

## Setup

### Procedures

- ☣️ Initiate an RDP session to the Kali attack host `trex (75.2.0.70)` if one
doesn't already exist

  | Destination | Username | Password
  |  - | - | -
  | 75.2.0.70 | op1 | Atrocious-Cathedral

- ☣️ Close any Firefox windows. In a new terminal window, run the following
command to open Firefox via proxy

  ```bash
  proxychains4 -f /etc/proxy-prot-test-5.conf firefox
  ```

- From your localhost, initiate an RDP session to the protections Jumpbox host
`jumpbox2 (17.56.0.38)` if one does not already exist.

  | Destination | Username | Password
  |  - | - | -
  | 17.56.0.38 | op1 | Atrocious-Cathedral

- From the jumpbox, open Edge and browse to `https://sso.islasorna.org/`, and log
in using the below domain user credentials

  | Destination | Username | Password
  |  - | - | -
  | https://sso.islasorna.org/ | rtembo | Ironwood-Vineyard

- When prompted for the MFA token, switch to the existing Kali RDP session and
open a new terminal window if one does not already exist. Execute the TOTP CLI
utility to generate a new token using the following command, entering the
following password when prompted. Copy the OTP and paste it into the SSO portal,
then click Continue.

  | Password
  |  -
  | Dreamland-Gondola

  ```bash
  totp-cli generate protsso rtembo
  ```

  - ***Expected Output***

    ```text
    Password: ***
    ######
    ```

- Once you are logged into the SSO dashboard, open the Edge menu (3 dots in the
upper right corner), then select `More Tools` > `Developer Tools`. Click the
`Application` tab (expand the Developer Tools pane to make the tab names
appear). Under Storage, expand `Cookies` and select the
`https://sso.islasorna.org/` site. copy the `authentik_session` and
`authentik_csrf` cookie values to the Kali machine to use for Step 1 (recommend
pasting them in a text editor with clear labels to differentiate between the
two). DO NOT log out of your SSO session or close the browser tab.

## Step 1 - Initial Access and Persistence

### Voice Track

The adversary logs into the victim environment SSO as user `rtembo` by replaying
a previously stolen session cookie (whitecarded). Once in the SSO environment as
the victim user, the adversary enrolls the user in a backup MFA method by
enabling static MFA backup tokens, which the adversary saves.

### Procedures

- ☣️ From FireFox in the Kali attack host `trex (75.2.0.70)`, use Ctrl+Shift+P to
open a Private Window then browse to the victim SSO portal at
`https://sso.islasorna.org/`. Open `More Tools` then `Web Developer Tools` and
go to the `Storage` tab and then to the `Cookies` drop-down menu. For the SSO
portal site, replace the `authentik_session` cookie value with the corresponding
value obtained from the setup step for the legitimate user session. Click the +
sign to create a new cookie, set the name to `authentik_csrf`, and set the value
to the `authentik_csrf` value obtained from the noise step for the legitimate
user session. Edit the URL in the browser to replace it with
`https://sso.islasorna.org/` and then reload the page. You should now be
authenticated into the SSO portal as the `rtembo` user. Confirm the presence of
AWS and Guacamole applications in the SSO dashboard.

- 📸 Screenshot the following items:
  - 📺 The RDP window

- ☣️ In your SSO dashboard tab, right-click to open the settings page in a new
tab, then click on the MFA devices menu. Click "Enroll", then select "Static
Tokens". Take a screenshot of the displayed tokens, then click "Continue" on the
page. Confirm that the list of enabled MFA methods for the user now contains
static tokens.

- 📸 Screenshot the following items:
  - 📺 The RDP window

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Stage | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | - | -
| Initial Access | T1133 | External Remote Services | Linux | Adversary authenticates to victim SSO as `rtembo` via  stolen cookies from session replay (via browser authentication) | Critical | Early | Adversary logs into victim SSO as `rtembo` | sabertooth (10.23.2.101) | rtembo | - | [1]
| Initial Access | T1078.002 | Valid Accounts: Domain Accounts | Linux, Identity Provider | Adversary authenticates to victim SSO as `rtembo` | Critical | Early | Adversary authenticates to victim SSO as `rtembo` via  stolen cookies from session replay (via browser authentication) | sabertooth (10.23.2.101) | rtembo | - | [1]
| Persistence | T1098.005 | Account Manipulation: Device Registration | Linux, Identity Provider | rtembo enrolls a static MFA token to https://sso.islasorna.org/ with an account previously accessed via stolen cookies | Critical | Early | Adversary adds a secondary MFA method to the `rtembo` account | sabertooth (10.23.2.101) | rtembo | - | [1]

## Step 2 - Collection and Exfiltration

### Voice Track

Using the login session as `rtembo`, the adversary accesses the victim
organization's AWS environment from the SSO dashboard. Within the AWS console,
the adversary enumerates S3 bucket contents and exfiltrates S3 bucket files one
by one to their local attacker machine.

### Procedures

- ☣️ Return to the browser tab with the SSO dashboard and click the Authentik icon
in the top-left to return to the SSO dashboard. Right-click the AWS icon to open
in a new tab. The AWS console will log you in automatically

- ☣️ In the AWS Console Home, ensure the region in the top-right says `us-east-1`.
If it does not, click the region and manually select `us-east-1` in the
dropdown.

- ☣️ In the AWS console, search for "S3" and right-click to open "S3" in a new
tab. Scroll to "General purpose buckets" to view the list of available S3
buckets

- 📸 Screenshot the following items:
  - 📺 The RDP window

- ☣️ Select the `TBD` bucket to view its folders. Click on the first folder to
enter it. One at a time going down the file list alphabetically, select and
download each file individually. If a selected entry is a subfolder, enter it
and download all of its files before going returning to the parent folder and
continuing from where you left off. Once finished with the primary folder, go
back to the top level in the bucket and then do the same for the remaining
folders, one at a time. Note: this is very tedious and manual, as AWS does not
allow bulk downloads via web GUI. The whole process can take around 15 minutes.

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Stage | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | - | -
| Lateral Movement | T1021.007 | Remote Services: Cloud Services | IaaS | rtembo connects to AWS Console | Critical | Mid | Adversary accesses the victim company's AWS account | - | rtembo | - | [1]
| Defense Evasion | T1078.004 | Valid Accounts: Cloud Accounts | IaaS, Identity Provider | Adversary successfully authenticated to AWS Console using stolen rtembo session cookie | High | Mid | Adversary authenticates to the victim company's AWS account as `rtembo` | - | rtembo | - | [1]
| Discovery | T1619 | Cloud Storage Object Discovery | IaaS | rtembo accessed S3 buckets in AWS Console | Low | Mid | Adversary uses AWS S3 console to list S3 buckets | - | rtembo | - | [1]
| Discovery | T1619 | Cloud Storage Object Discovery | IaaS | rtembo accesses S3 bucket contents in AWS Console | High | Late | Adversary uses AWS S3 console to view S3 bucket contents | - | rtembo | - | [1]
| Exfiltration | T1048.002 | Exfiltration Over Alternative Protocol: Exfiltration Over Asymmetric Encrypted Non-C2 Protocol | IaaS | rtembo downloads S3 bucket contents from AWS Console | Critical | Late | Adversary uses AWS S3 console to download S3 bucket contents, one file at a time. | - | rtembo | - | [1]

## End of Test

### Voice Track

This step includes the shutdown procedures for the end of this Protections Test

### Procedures

- In your RDP session to the protections jumpbox, sign out of the SSO session in
Edge and close the browser. Close all other windows and sign out.

- In your RDP session to Kali, log out of the AWS console and close the AWS tab.
Log out of the SSO dashboard, and close Firefox.

- From Kali, navigate to the terminal running the C2 server and terminate it via
'ctrl+c'. Then run the following command to copy the logs to the appropriate
folder in the red team S3 bucket:

  ```bash
  aws s3 cp /opt/kalidev/clickfix_qilin/Resources/controlServer/logs.txt s3://evals-red-storage/er8/default_vendor/protections_$(date +"%Y%m%d")/c2_logs_$(date +"%Y%m%d").txt
  ```

- Close all windows on Kali and sign out.
