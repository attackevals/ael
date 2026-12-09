# Scenario Overview

ARMORY CASTLE gains initial access to a victim organization by exploiting a web application on an edge device. Using the remote code execution gained from the exploit, the adversary installs a webshell on a different web application running on the same compromised edge device to achieve persistence and perform internal network reconnaissance via port scans. The scans discover an internal vCenter EC2 host, which the adversary accesses using previously obtained SSH credentials and a TCP proxy between the edge device and the vCenter host. 

Once ARMORY CASTLE has SSH access to the victim organization's vCenter EC2 instance, the adversary discovers and laterally moves to the ESXi and vCenter server appliance virtual machines. The adversary then ingresses and installs a malicious Java servlet filter on the vCenter server appliance to sniff login credentials. 

Through the malicious servlet filter, the adversary captures privileged vSphere user credentials and uses them to log into vSphere and create an offline clone of an Active Directory Domain Controller virtual machine. The adversary then creates a temporary Linux virtual machine in vSphere, mounts the cloned domain controller's drive to it, and exfiltrates the Active Directory domain database file and SYSTEM registry hive. 

After cleaning up exfiltration and credential access activity, ARMORY CASTLE creates a new local user account on the vCenter server appliance and uses it to transfer the BRICKSTORM Golang-based backdoor to the vCenter server appliance and execute it. The backdoor masquerades as a legitimate vCenter utility and delays execution for 20 minutes prior to connecting to the adversary's C2 server using TLS traffic tunneled through a secure websocket. Using BRICKSTORM, the adversary exfiltrates the vCenter database file, deletes artifacts, and clears kernel logs on the system.

![detections_op_flow.png](../Resources/Images/detections_op_flow.png)

## Overview

### Step 1 - Initial Access

ARMORY CASTLE performs initial access by scanning the victim organization's external devices and exploiting a React2Shell vulnerability on an edge device hosting various web applications and the victim organization's SSO platform. Using the exploit, the adversary achieves 
remote code execution (RCE) on the target device.

![detections_step1_diagram.png](../Resources/Images/detections_step1_diagram.png)

### Step 2 - Persistence

Once ARMORY CASTLE obtains RCE on the edge device, they discover information about the current user and the Apache Tomcat web server running on the same host. Using this information, ARMORY CASTLE creates a Perl webshell on the victim Apache Tomcat installation to achieve persistence.

![detections_step2_diagram.png](../Resources/Images/detections_step2_diagram.png)

### Step 3 - Discovery and Lateral Movement

Once ARMORY CASTLE is able to run commands on the edge device through the webshell, they perform network reconnaissance and internal port scans to look for lateral movement targets, resulting in the discovery of a vCenter EC2 host. To facilitate lateral movement via SSH, the adversary proxies traffic between the edge device and the internal vCenter EC2 host. ARMORY CASTLE then uses SSH credentials obtained from a previous campaign (whitecarded) to SSH into the vCenter EC2 host as a legitimate user.

![detections_step3_diagram.png](../Resources/Images/detections_step3_diagram.png)

### Step 4 - Discovery and Lateral Movement

Once ARMORY CASTLE has SSH access to the victim organization's vCenter EC2 instance, the adversary discovers the ESXi and vCenter server appliance virtual machines running on the EC2 instance, as well as locally stored SSH credentials and internal documents containing access instructions for the virtual machines. The adversary pivots to the ESXi virtual machine via SSH and enumerates information about the vCenter server appliance, and then pivots to the vCenter server appliance through SSH from the EC2 instance.

![detections_step4_diagram.png](../Resources/Images/detections_step4_diagram.png)

### Step 5 - Credential Access

Once ARMORY CASTLE has SSH access to the vCenter server appliance, the adversary uses the existing proxy to create an SSH tunnel to the vCenter
server appliance through the EC2 instance. The adversary uses this SSH tunnel to transfer a malicious servlet filter to the vCenter server appliance. ARMORY CASTLE installs the filter and uses it to sniff HTTP POST requests for SSO logins to obtain vSphere client web login credentials. 

As a result, when a legitimate privileged user logs into vSphere as part of their normal business activity, the adversary captures their credentials using the malicious servlet filter and gains privileged access to vSphere. To leverage the UI-based vSphere access, the adversary creates another TCP proxy to access the internal vSphere web page via the compromised edge device.

![detections_step5_diagram.png](../Resources/Images/detections_step5_diagram.png)

### Step 6 - Credential Access and Exfiltration

ARMORY CASTLE logs into vSphere, discovers an Active Directory Domain Controller virtual machine, and creates an offline clone of it. The adversary then creates a temporary Linux virtual machine in vSphere, mounts the cloned domain controller's drive to it, and exfiltrates the Active Directory domain database file and SYSTEM registry hive from the mounted drive. After exfiltration, the adversary deletes evidence of the file transfers and then removes the cloned domain controller and temporary Linux virtual machine.

![detections_step6_diagram.png](../Resources/Images/detections_step6_diagram.png)

### Step 7 - Command & Control and Exfiltration

After exfiltrating the Active Directory domain database file, ARMORY CASTLE creates a new local account on the vCenter server appliance and uses it to transfer the BRICKSTORM Golang-based backdoor to the vCenter server appliance, through previously established SSH tunnels and proxies. 

The adversary uses the new local account to execute the BRICKSTORM backdoor, which masquerades as a legitimate vCenter utility. The backdoor delays execution for 20 minutes prior to connecting to the adversary's C2 server using TLS traffic tunneled through a secure websocket. BRICKSTORM enumerates files on the vCenter server appliance and then stages, compresses, and exfiltrates the vCenter database file. After exfiltration, BRICKSTORM deletes artifacts and clears kernel logs on the system.

![detections_step7_diagram.png](../Resources/Images/detections_step7_diagram.png)
