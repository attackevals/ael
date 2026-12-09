# ClickFix/Qilin Noise Scenario

## Step 0 - Setup

### Procedures

- No setup needed for noise

## Step 1 - Morning Login & Session Establishment

### Voice Track

User `esattler` logs on to their workstation, remotely from home, at the start
of the day and performs routine tasks such as checking email, opening
applications, opening file explorer, editing local documents, and accessing
shared files. `esattler` inputs the incorrect password a few times before
successfully logging in to SSO. The user also generates backup MFA tokens and
saves them to their workstation. These activities represent typical user
behavior during the initial access phase of a workday, simulating normal
interactions with corporate resources and setting the stage for subsequent
administrative actions.

### Procedures

- 👻 Notify your Execution Coordinator that you are starting execution of the
Detections MANUAL noise step. From the Windows jumpbox `jumpbox (11.11.110.37)`,
open Edge and browse to `https://sso.islanublar.net/`. In the authentication
screen, enter `esattler` into the username field. In the password field, enter
**12345** and press Enter. Once this fails, repeat the failed login for a second
time.

  | Destination | Username | Password
  |  - | - | -
  | https://sso.islanublar.net/ | esattler | 12345

- 👻 After two failed login attempts, input the correct password to advance to the
MFA step.

  | Destination | Username | Password
  |  - | - | -
  | https://sso.islanublar.net/ | esattler | Pixel-Sunset

- 👻 When prompted for the MFA token, switch to the existing Kali RDP session and
open a new terminal window if one does not already exist. Execute the TOTP CLI
utility to generate a new token using the following command, entering the
following password when prompted. Copy the OTP and paste it into the SSO portal,
then click Continue.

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

- 👻 In the SSO dashboard, open the Guacamole application in a new tab and select
the domain workstation host `dimetrodon` to connect to it. When prompted,
provide the following credentials. Set `islanublar.net` as the domain.

  | Destination | Username | Password | Domain
  |  - | - | - | -
  | dimetrodon | esattler | Pixel-Sunset | islanublar.net

- Note: when copy-pasting or transferring files through the Guacamole session, you
will need to use the Guacamole menu, which is hidden unless explicitly activated
using Ctrl+Alt+Shift (if on Mac, use ctrl+option+shift). Once the menu appears,
you can use the clipboard box to interact with the clipboard for the Guacamole
session. If you are using a mobile or touchscreen device that lacks a keyboard,
you can also show the menu by swiping right from the left edge of the screen. To
hide the menu, you press Ctrl+Alt+Shift again (if on Mac, use ctrl+option+shift)
or swipe left across the screen.

- 👻 Return to the SSO dashboard, open account settings (cog icon) in a new tab and
select the MFA Devices tab on the left. Click `Enroll`, then `Static Tokens`.
Copy the tokens, switch to your Guacamole RDP session to the domain workstation,
and open notepad. Open the Guacamole sidebar menu and paste the MFA tokens in
the clipboard. Exit the sidebar menu and paste the tokens in the open notepad
file and then save the file as `C:\Users\esattler\Desktop\backuptokens.txt` with
save-as type set to `All Files`. Close notepad when finished.

- 👻 Go back to the SSO static tokens browser tab and click `Continue` and confirm
that `Static Tokens` shows up in the list of MFA devices for the user.

- 👻 In your Guacamole session to the workstation, open File Explorer and browse
the Downloads, Documents, and Desktop folders one at a time, respectively. In
the Desktop folder, review the list of files. Pause briefly to simulate a user
looking for a file they recently saved.

- 👻 In the workstation, open Firefox and browse to `https://sso.islanublar.net/`.
Log in using the following credentials.

  | Destination | Username | Password
  |  - | - | -
  | https://sso.islanublar.net/ | esattler | Pixel-Sunset

- 🕑 Record the timestamp

- 👻 When prompted for an MFA token, select `Select another authentication method`,
then select `Recovery keys`.

- 👻 Open the `backuptokens.txt` file from the Desktop folder in notepad. Scroll
through the file briefly, copy the **final** token, and then close the file
without making changes.

- 👻 Go back to the SSO login page in Firefox and paste the copied code and log in.

- 👻 Open a new tab in Firefox and navigate to Outlook at
`https://mammoth.islanublar.net/owa`. Log in using the provided credentials

  | Destination | Username | Password
  |  - | - | -
  | https://mammoth.islanublar.net/owa | islanublar.net\esattler | Pixel-Sunset

- 👻 In the Outlook web interface, click on the 'Inbox' folder to view your emails.
Open each email one at a time, leaving it open for a few seconds to simulate a
user browsing through their inbox.

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Credential Access | T1110.001 | Brute Force: Password Guessing | IaaS | esattler fails SSO login on giantsloth (10.22.2.101) | Benign | esattler fails SSO login with incorrect password, then successfully logs in with correct password | giantsloth (10.22.2.101) | esattler | - | -
| Initial Access | T1133 | External Remote Services | Windows | esattler successfully authenticates on giantsloth (10.22.2.101) from a remote address | Benign | esattler logs into SSO | giantsloth (10.22.2.101) | esattler | - | -
| Initial Access | T1078.002 | Valid Accounts: Domain Accounts | Windows | esattler successfully authenticates through SSO on giantsloth 10.22.2.101 | Benign | User authenticates to SSO using legitimate credentials for `esattler` | giantsloth (10.22.2.101) | esattler | - | -
| Persistence | T1556.006 | Modify Authentication Process: Multi-Factor Authentication | IaaS | esattler generates static MFA backup tokens in Authentik | Benign | esattler generates static MFA backup tokens. | giantsloth (10.22.2.101) | esattler | - | -
| Initial Access | T1021.001 | Remote Services: Remote Desktop Protocol | Windows | esattler logs into dimetrodon (10.22.4.101) | Benign | esattler RDPs into workstation through Guacamole | dimetrodon (10.22.4.101), iguanadon (10.22.2.103) | esattler | - | -
| Credential Access | T1552.001 | Unsecured Credentials: Credentials In Files | Windows | notepad.exe saves `C:\Users\esattler\Desktop\backuptokens.txt` | Benign | esattler saves backup MFA tokens to Desktop at `backuptokens.txt` | dimetrodon (10.22.4.101) | esattler | - | -
| Discovery | T1083 | File and Directory Discovery | Windows | explorer.exe lists and traverses directories on dimetrodon (10.22.4.101) | Benign | esattler browses file explorer, reviews and lists files and directories | dimetrodon (10.22.4.101) | esattler | - | -
| Collection | T1005 | Data from Local System | Windows | notepad.exe opens and reads `C:\Users\esattler\Desktop\backuptokens.txt` | Benign | esattler opens and views local file, `backuptokens.txt`, on desktop | dimetrodon (10.22.4.101) | esattler | - | -
| Initial Access | T1078.002 | Valid Accounts: Domain Accounts | Windows | esattler successfully authenticates to Outlook Web Access on mammoth (10.22.2.100) | Benign | esattler opens a web browser and successfully logs into Outlook Web Access using valid credentials | dimetrodon (10.22.4.101), mammoth (10.22.2.100) | esattler | - | -
| Collection | T1114.002 | Email Collection: Remote Email Collection | Windows | esattler has inbox activity on mammoth (10.22.2.100) | Benign | esattler reviews email inbox and opens multiple email messages to read their contents | mammoth (10.22.2.100) | esattler | - | -

## Step 2 - Outlook Web Access and File Management

### Voice Track

User `esattler` travels into the office for the second half of the day.
`esattler` logs into Outlook again (if needed) and continues managing files.
After creating a new file, the user sends an email out to the team with an
attached new file.

### Procedures

- Notify your Execution Coordinator that you are starting execution of the
Detections MANUAL noise step. From the Windows jumpbox `jumpbox (11.11.110.37)`,
RDP into the workstation `dimetrodon (10.22.4.101)`

  | Destination | Username | Password
  |  - | - | -
  | dimetrodon.islanublar.net | islanublar\esattler | Pixel-Sunset

- 👻 Open File Explorer and navigate to the mapped network share drive located at
`Z:\`. If the shared drive is not already mapped, open a **non-elevated**
PowerShell terminal and run the following command to map it: `net use Z:
\\stego.islanublar.net\projects /user:islanublar.net\esattler Pixel-Sunset`.
Once the shared drive is accessible, browse through the directories and review
the list of files.

- 👻 Launch Notepad from the Start Menu to create a new blank document for meeting
notes, reporting and status documentation.

- 👻 In the document, copy and paste the following narrative content text: `Weekly
Meeting Summary: Project Milestones, Task Progress, and Meeting Notes`. Save the
document to Desktop as `Weekly Meeting Summary.txt` and then close notepad.

  ```cmd
  Weekly Meeting Summary: Project Milestones, Task Progress, and Meeting Notes
  ```

- 👻 After saving the document to Desktop, go back into File Explorer and
copy/paste the file (`Weekly Meeting Summary.txt`) to the `Z:\` shared drive to
ensure team visibility and centralized storage.

- 👻 Return to your Outlook tab in Firefox and composes a new email to the team.
Select `New` in the top left of the Outlook window and in the `To` field, enter
the following user emails one at a time: `imalcolm@islanublar.net`,
`jhammond@islanublar.net`, and `lmurphy@islanublar.net`.
In the subject line,
enter `Weekly Meeting Summary`, and in the body of the email, copy/paste this
brief message: `Weekly Meeting Summary`. Attach the newly created `Weekly
Meeting Summary.txt` document from the **shared drive**. Click send to send the
email out to the team. Go to your Sent outbox to verify that the email was sent.

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Initial Access | T1021.001 | Remote Services: Remote Desktop Protocol | Windows | esattler logs into dimetrodon (10.22.4.101) from a remote IP | Benign | esattler RDPs into workstation | dimetrodon (10.22.4.101) | esattler | - | -
| Initial Access | T1078.002 | Valid Accounts: Domain Accounts | Windows | esattler successfully authenticates into dimetrodon (10.22.4.101) | Benign | esattler authenticates into the workstation. | dimetrodon (10.22.4.101) | esattler | - | -
| Discovery | T1083 | File and Directory Discovery | Windows | explorer.exe lists and traverses directories on dimetrodon (10.22.4.101) | Benign | esattler browses file explorer, reviews and lists files and directories | dimetrodon (10.22.4.101) | esattler | - | -
| Collection | T1039 | Data from Network Shared Drive | Windows | esattler accesses a network shared drive \\stego.islanublar.net\projects | Benign | esattler accesses a network shared drive, browses its files, and accesses some of them | dimetrodon (10.22.4.101), stego (10.22.3.101) | esattler | - | -
| Collection | T1074.002 | Data Staged: Remote Data Staging | Windows | esattler saves a file `Weekly Meeting Summary.txt` to the Desktop and to the network share \\stego.islanublar.net\projects | Benign | esattler creates new .txt document, saves to Desktop, then copies it to the network share | dimetrodon (10.22.4.101), stego (10.22.3.101) | esattler | - | -
| Initial Access | T1566.001 | Phishing: Spearphishing Attachment | Windows | esattler sends an email with an attachment `Weekly Meeting Summary.txt`. | Benign | esattler sends email with meeting notes to team distribution list with attached document | dimetrodon (10.22.4.101), mammoth (10.22.2.100) | esattler | - | -
| Exfiltration | T1567 | Exfiltration Over Web Service | Windows | esattler sends an email with an attachment `Weekly Meeting Summary.txt` | Benign | esattler sends attachment from shared drive to team distribution list via Outlook Web Access | dimetrodon (10.22.4.101), mammoth (10.22.2.100), stego (10.22.3.101) | esattler | - | -
