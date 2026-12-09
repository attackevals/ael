# Protections Test Noise Scenario

## Setup

### Procedures

- From your local host, RDP to the protections jumpbox `jumpbox2 (17.56.0.38)`
using the below credentials if no such session already exists.

  | Destination | Username | Password
  |  - | - | -
  | 11.11.110.37 | op1 | Atrocious-Cathedral

- If not already open, RDP to the kali workstation `trex (75.2.0.70)` using the
below credentials.

  | Destination | Username | Password
  |  - | - | -
  | 75.2.0.70 | op1 | Atrocious-Cathedral

## Step 1 - Initial Access, File Operations and vCenter Administrative Actions

### Voice Track

The legitimate user `kmalcolm` logs into the SSO environment using legitimate
credentials. Once in the SSO environment, the user logs into the Linux
workstation via Guacamole and conducts normal administrative actions such as
checking connectivity, checking system status, and creating documents.

### Procedures

- 👻 Navigate to your RDP session on the protections jumpbox. Launch Edge, browse
to `https://sso.islasorna.org/`, and log in using the below domain user
credentials

  | Destination | Username | Password
  |  - | - | -
  | https://sso.islasorna.org/ | kmalcolm | Orbit-Candle

- 👻 When prompted for an MFA token, navigate to your Kali RDP session. Run the
command below and enter the password to obtain the MFA code for `kmalcolm`.
Once
obtained, navigate back to the jumpbox, paste the code into the SSO prompt, and
press enter to log in.

  | Password
  |  -
  | Dreamland-Gondola

  ```bash
  totp-cli generate protsso kmalcolm
  ```

  - ***Expected Output***

    ```text
    ######
    ```

- 👻 From the SSO dashboard, open the Guacamole application in a new tab. Select
the Linux workstation `gigano` to connect to it. Log into the workstation using
the credentials below.

  | Username | Password
  |  - | -
  | kmalcolm | Orbit-Candle

- 👻 Once logged into the Linux workstation, open a terminal by navigating to Open
Applications -> System -> xfce terminal.
Run the following command to confirm
the current user's identity.

  ```bash
  whoami
  ```

  - ***Expected Output***

    ```text
    kmalcolm
    ```

- 👻 In the open terminal, open a new tab. Create a new directory using the command
below. Press Ctrl+Alt+Shift to open the Guacamole UI menu. Paste the contents
from the code block below into the clipboard menu, and then press Ctrl+Alt+Shift
again to close the Guacamole UI menu. Paste the contents in the terminal tab and
execute them

  ```bash
  mkdir Reminder
  
  cd Reminder
  ```

- 👻 Type nano to open the nano text editor. Press Ctrl+Alt+Shift to open the
Guacamole UI menu. Paste the contents from the code block below into the
clipboard menu.
Press Ctrl+Alt+Shift again to navigate back to the open nano
session and paste the contents into the editor.
Save the file by pressing
Ctrl+o. Name the file `reminder.txt`.
Press Ctrl+x to close the editor.

  ```bash
  To do:
  
  - inventory brushes
  
  - buy new rock hammers
  
  - find a fedora
  
  - bring dino repellant
  ```

- 👻 Create a new crontab entry by typing `crontab -e` into the terminal. When
prompted for a text editor, choose 1, i.e. nano. Using the same paste
instructions from previous steps, copy the following code block and paste it
into the terminal. Press Ctrl+x to save and exit.

  ```bash
  0 9 * * * DISPLAY=:0 notify-send "Reminder" "$(cat /home/kmalcolm/Reminder/reminder.txt)"
  ```

  - ***Expected Output***

    ```text
    crontab: installing new crontab
    ```

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Stage | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | - | -
| Initial Access | T1133 | External Remote Services | Linux | Legitimate user authenticates to SSO as `kmalcolm` | Benign | Early | Legitimate user logs into victim SSO as `kmalcolm` | sabertooth (10.23.2.101) | kmalcolm | - | -
| Initial Access | T1078.002 | Valid Accounts: Domain Accounts | Linux | Legitimate user authenticates to victim SSO as `kmalcolm` | Benign | Early | Legitimate user authenticates to victim SSO using legitimate credentials for `kmalcolm` | sabertooth (10.23.2.101) | kmalcolm | - | -
| Initial Access | T1078.002 | Valid Accounts: Domain Accounts | Linux | `kmalcolm` logs into `gigano (10.23.4.104)` | Benign | Early | Legitimate user logs into victim workstation as `kmalcolm` | gigano (10.23.4.104) | kmalcolm | - | -
| Initial Access | T1021.001 | Remote Services: Remote Desktop Protocol | Linux | `kmalcolm` logs into `gigano (10.23.4.104)` over RDP | Benign | Early | Legitimate user RDPs into victim workstation as `kmalcolm` | gigano (10.23.4.104), diplo (10.23.2.103) | kmalcolm | - | -
| Discovery | T1033 | System Owner/User Discovery | Linux | `kmalcolm` executes `whoami`. | Benign | Early | Legitimate user `kmalcolm` uses `whoami` to confirm they are logged in as the correct user | gigano (10.23.4.104) | kmalcolm | - | -
| Execution | T1059.004 | Command and Scripting Interpreter: Unix Shell | Linux | `kmalcolm` executes bash commands | Benign | Early | Legitimate user `kmalcolm` executes bash commands | gigano (10.23.4.104) | kmalcolm | - | -
| Collection | T1074.001 | Data Staged: Local Data Staging | Linux | Legitimate user `kmalcolm` creates `Reminder` directory and `reminder.txt` file. | Benign | Early | Legitimate user `kmalcolm` creates directory and text file for potential exfiltration | gigano (10.23.4.104) | kmalcolm | - | -
| Persistence | T1053.003 | Scheduled Task/Job: Cron | Linux | Legitimate user `kmalcolm` creates cronjob using crontab. | Benign | Early | Legitimate user `kmalcolm` creates cronjob for repeated display of file contents | gigano (10.23.4.104) | kmalcolm | - | -

## End of Test

### Voice Track

This step includes the shutdown procedures for the end of this Protections Test

### Procedures

- Log out of the Linux workstation and close the Guacamole tab.

- Log out of the SSO dashboard and close the browser on the jumpbox.
