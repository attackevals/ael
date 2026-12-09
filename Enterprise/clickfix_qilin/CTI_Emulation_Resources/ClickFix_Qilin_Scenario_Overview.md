# Scenario Overview

By leveraging ClickFix social engineering, an initial access broker adversary tricks a victim user into running a malicious command as part of a fake human verification workflow. The command executes obfuscated scripts, which ultimately download and execute a Lumma infostealer installer. The infostealer collects and exfiltrates the user's domain credentials and backup MFA tokens, which are then sold to a Qilin ransomware affiliate behind the scenes. 

The ransomware affiliate uses the purchased credentials to authenticate to the victim organization's SSO and access the domain controller through Guacamole. There, the ransomware affiliate ingresses and executes various credential access and network scanning tools, and then uses PowerShell to search for sensitive files. Collected files are compressed and exfiltrated to adversary-controlled infrastructure.

After performing credential access, collection, and exfiltration, the ransomware affiliate deploys the Qilin ransomware. The ransomware deletes volume shadow copies, continuously clears Windows event logs, self-propagates to domain hosts, stops services and processes that could interfere with encryption, encrypts files using AES, and defaces target host desktops with a ransomware image.

After executing the ransomware, the Qilin ransomware affiliate performs persistence on the domain controller by creating scheduled tasks and modifying the Windows registry to execute the ransomware on user logon.

![detections_op_flow.png](../Resources/Images/detections_op_flow.png)

## Overview

### Step 1 - Initial Access

The initial access broker leverages a legitimate, but compromised website to use ClickFix to socially engineer the victim user. When the user visits the compromised site, their browser executes malicious JavaScript that performs browser fingerprinting, displays a fake ClickFix human verification workflow screen, and populates the victim's clipboard with a malicious command. The victim follows the on-screen prompts, which causes them to paste and execute the malicious command through the Windows run dialog box. The command downloads and executes a series of obfuscated JavaScript and PowerShell scripts, which ultimately downloads and executes a Lumma infostealer installer. 

When executed, the installer drops several files, including a batch script that it then executes. The batch script checks for certain security software processes and then delays further execution by repeatedly pinging `localhost`.

![detections_step1_diagram.png](../Resources/Images/detections_step1_diagram.png)

### Step 2 - Credential Access, Collection, and Exfiltration

Once the Lumma installer batch script finishes delaying initial execution, it reconstructs a legitimate AutoIt script executor and a malicious AutoIt compiled script. It then executes the AutoIt script, which performs process hollowing on a 32-bit target process to execute an embedded Lumma infostealer payload.

On execution, the Lumma infostealer first performs anti-sandbox checks by waiting for human-like mouse movements. The infostealer then downloads a configuration file from the C2 server, enumerates directories for files of interest, and steals sensitive Firefox files for browser credentials, cookies, and history. Collected files are compressed into zip archives and exfiltrated via HTTPS POST requests to the C2 server. One of the exfiltrated files of interest contains static MFA backup tokens for the victim user. This file, along with the exfiltrated Firefox credentials, allows the adversary to later sell access to the victim domain user account as part of their Initial Access Broker service.

![detections_step2_diagram.png](../Resources/Images/detections_step2_diagram.png)

### Step 3 - Initial Access and Discovery (RAS)

Behind the scenes, the initial access broker adversary sells the MFA tokens and domain credentials for the victim user to a second adversary, a Qilin ransomware affiliate. The Qilin ransomware affiliate uses the purchased domain admin credentials and backup MFA token to authenticate to the victim environment's SSO and connect to the Domain Controller over Guacamole.

Once on the Domain Controller, the ransomware affiliate executes various PowerShell commands to perform Active Directory-related discovery.

![detections_step3_diagram.png](../Resources/Images/detections_step3_diagram.png)

### Step 4 - Collection and Exfiltration (RAS)

On the domain controller, the Qilin ransomware affiliate ingresses a malicious zip archive containing a malicious batch script, Rclone, a network scanner tool, and credential access tools. The ransomware affiliate extracts and executes these tools, executes PowerShell commands to search for sensitive files, and manually previews collected files. The affiliate then compresses and exfiltrates the collected files to attacker-controlled infrastructure via Rclone.

![detections_step4_diagram.png](../Resources/Images/detections_step4_diagram.png)

### Step 5 - Impact (RAS)

The Qilin ransomware affiliate ingresses and executes the Qilin ransomware on the domain controller. The ransomware enumerates domain hosts, deletes all volume shadow copies, continuously clears Windows event logs, propagates to domain hosts using PsExec, stops services and processes that could interfere with encryption, and traverses through the file system to encrypt files using AES. The ransomware also drops a ransom note in affected directories and changes the wallpaper to a ransomware image.

![detections_step5_diagram.png](../Resources/Images/detections_step5_diagram.png)

### Step 6 - Post-Ransomware Persistence

After executing the ransomware, the Qilin ransomware affiliate achieves persistence on the domain controller by creating scheduled tasks and modifying the Windows registry. The scheduled task will execute the ransomware on user logon, and the Registry Run key modifications will execute the ransomware on any user logon.

![detections_step6_diagram.png](../Resources/Images/detections_step6_diagram.png)
