# ARMORY CASTLE Noise Scenario

## Step 0 - Setup

### Voice Track

The following procedures setup noise for the ARMORY CASTLE Scenario.

### Procedures

- From your local host, RDP to the Windows jumpbox `jumpbox (11.11.110.37)` if an
RDP session does not already exist.

  | Destination | Username | Password
  |  - | - | -
  | 11.11.110.37 | op1 | Atrocious-Cathedral

- In the jumpbox, open Edge, browse to the SSO URL `https://sso.islanublar.net/`,
and log in as `dnedry`

  | Destination | Username | Password
  |  - | - | -
  | `https://sso.islanublar.net/` | dnedry | Dune-Nebula

- When prompted for the MFA token, switch to the existing Kali RDP session and
open a new terminal window. Execute the TOTP CLI utility to generate a new token
using the following command, entering the following password when prompted. Copy
the OTP and paste it into the SSO portal, then click Continue.

  | Password
  |  -
  | Dreamland-Gondola

  ```bash
  totp-cli generate detsso dnedry
  ```

  - ***Expected Output***

    ```text
    Password: ***
    ######
    ```

- In the SSO dashboard, open the Guacamole application in a new tab and click the
Linux workstation `hippodraco` to RDP into it. When prompted, provide the
following credentials.

  | Destination | Username | Password
  |  - | - | -
  | hippodraco | dnedry | Dune-Nebula

## Step 1 - vCenter ESXi Admin Ops - VM Activity

### Voice Track

The VMware vCenter administrator conducts routine virtualization infrastructure
management and maintenance activities to ensure availability, performance, and
operational stability across the enterprise environment. Additionally, the
vCenter administrator performs secure remote access to ESXi for diagnostics and
configuration validation. These routine administrative procedures help maintain
system reliability, support business continuity requirements, and ensure the
virtual infrastructure remains compliant with organizational, operational, and
security standards.

### Procedures

- 👻 From the Linux workstation `hippodraco`, open Firefox and navigate to the
VMware vSphere management portal at `https://vcenter.islanublar.net:9443`. Sign
into vCenter using the provided authorized administrative credentials.

  | Destination | Username | Password
  |  - | - | -
  | https://vcenter.islanublar.net:9443/ui/#/login (192.168.122.66) | root | tester123$

- 👻 You will now be on the ESXi Host Client page. On the left hand side, navigate
to Virtual Machines. Under Virtual Machines, find `vcenter01`. Right click the
VM. Select `Snapshots` → `Take a Snapshot`. Under "Name", enter `vcenter01 test
snapshot`. Leave the rest as default. Click `Take Snapshot`. Open the Recent
Tasks pane at the bottom and wait for the task to complete before proceeding to
the next step. This may take a few minutes.

- 📸 Screenshot the following items:
  - 📺 The RDP window

- 👻 Verify the snapshot by right-clicking `vcenter01` under Virtual machine.
Select Snapshots → Manage Snapshots to see the snapshot tree.
Select the
snapshot by selecting `vcenter01 test snapshot` in the tree and then click
`Delete Snapshot`. Confirm the deletion by clicking `Remove`. Observe the Recent
Tasks pane at the bottom and wait for the task to complete before proceeding to
the next step.

  - ***Expected Output***

    ```text
    Completed successfully
    ```

- 📸 Screenshot the following items:
  - 📺 The RDP window

- 👻 Under the same Virtual Machine display, click the button for `Create /
Register VM`. Select `Create a new virtual machine`. Click Next.
Under Name,
enter `Test VM`. Under Compatibility, leave as default. Under Guest OS Family,
select `Linux`. Under Guest OS Version, select `Ubuntu Linux (64-bit)`. Click
Next. Leave `Select storage` as default. Click Next.
Under Customize settings,
change the Host device dropdown under `CD/DVD Drive 1` to Datastore file. Select
ISOs -> `ubuntu-26.04-live-server-amd64.iso`. Click Next.
Review the settings
and click Finish.
Observe the Recent Tasks pane at the bottom and wait for the
task to complete before proceeding to the next step.

  - ***Expected Output***

    ```text
    Completed successfully
    ```

- 📸 Screenshot the following items:
  - 📺 The RDP window

- 👻 Once the VM is created, power on the VM by right-clicking the VM → Power →
Power On. Click on the VM to open the console.
Go through the Ubuntu
installation process to install Ubuntu on the VM. Press Enter for selecting
language and keyboard layout. For the installation type, select Ubuntu Server
(minimized). Choose the default setting by pressing Enter for the networking
portions.
For storage, choose defaults and select Done. A dialog box with
`Confirm destructive action` will appear. Select Continue and press Enter. For
profile configuration, enter `test` for all fields. Select `Skip For Now` when
asked for upgrading to Ubuntu Pro. Select Install OpenSSH server for SSH
configuration and press Done. Do not install additional snaps and press Done.
Observe the Recent Tasks pane at the bottom and wait for the task to complete
before proceeding to the next step.

- 📸 Screenshot the following items:
  - 📺 The RDP window

- Once installation is completed, power off the test machine right-clicking the VM
→ Power → Power Off. Then right click on the test machine and select Edit
Settings. Under the VM Hardware tab, change the dropdown for CD/DVD Drive 1 back
to Host Device and click Save. Power the VM back on.

- 👻 After the VM reboots, log in to the newly created Ubuntu VM as the `test`
user.

  | Username | Password
  |  - | -
  | test | test

- 👻 Run the following command to find the `192.168.122.X` IP address for the newly
created Linux VM. Save this IP address for the upcoming SSH command.

  ```bash
  ip a
  ```

- 👻 Open a new terminal on the **Linux workstation** `hippodraco`. Execute the
below command to SSH into the newly created Ubuntu VM using the vCenter EC2 host
`brachio` as a jumpbox. Make sure to replace `<ubuntu_vm_ip>` with the IP
address of the Ubuntu VM that you just obtained from the previous `ip a`
command. When prompted for the `test` user password, use `test`.

  | Username | Password
  |  - | -
  | dnedry | Dune-Nebula

  ```bash
  ssh -J dnedry@10.22.3.102 test@<ubuntu_vm_ip>
  ```

- 👻 After logging into the VM through SSH, run the following command.

  ```bash
  whoami
  ```

  - ***Expected Output***

    ```text
    test
    ```

- In the SSH session, type `exit` to close the SSH session. Power off the VM by
right-clicking the VM → Power → Power Off. Close any remaining terminal sessions
and log out of the vCenter web GUI by clicking on the user name in top right and
clicking Logout.

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Defense Evasion | T1078.003 | Valid Accounts: Local Accounts | Linux | vCenter Admin `root` logs into vCenter web interface. | Benign | Legitimate user account `root` logs into vCenter GUI | vcenter.islanublar.net (192.168.122.66) | root | - | -
| Defense Evasion | T1578.001 | Modify Cloud Compute Infrastructure: Create Snapshot | Linux | Legitimate administrator `root` creates a snapshot of the `vcenter01` VM using the web GUI. | Benign | vCenter admin `root` creates snapshot of the `vcenter01` VM for backup purposes. | vcenter.islanublar.net (192.168.122.66) | root | - | -
| Defense Evasion | T1578 | Modify Cloud Compute Infrastructure | Linux | vCenter admin deletes a test snapshot of the `vcenter01` VM using the web GUI. | Benign | vCenter admin deletes test snapshot of the `vcenter01` VM after verification that snapshots can be created successfully. | vcenter.islanublar.net (192.168.122.66) | root | - | -
| Defense Evasion | T1578.002 | Modify Cloud Compute Infrastructure: Create Cloud Instance | Linux | vCenter admin creates a new Ubuntu VM from an ISO in the datastore using the web GUI. | Benign | vCenter admin creates a new VM instance for testing and validation purposes. | vcenter.islanublar.net (192.168.122.66) | root | - | -
| Defense Evasion | T1578.002 | Modify Cloud Compute Infrastructure: Create Cloud Instance | Linux | vCenter admin completes installation of a new Ubuntu VM by using the web GUI. | Benign | vCenter admin completes Ubuntu installation for internal usage. | vcenter.islanublar.net (192.168.122.66) | root | - | -
| Defense Evasion | T1078.003 | Valid Accounts: Local Accounts | Linux | User `test` logs into the newly created Ubuntu VM. | Benign | User `test` logs into the newly created Ubuntu VM | test (192.168.122.X) | test | - | -
| Discovery | T1016 | System Network Configuration Discovery | Linux | User `test` executes the `ip a` command. | Benign | User `test` discovers the IP address of the Linux VM | test (192.168.122.X) | test | - | -
| Lateral Movement | T1021.004 | Remote Services: SSH | Linux | vCenter admin SSH's into the newly created Ubuntu VM after completing installation. | Benign | vCenter admin tests SSH connectivity to new Ubuntu installation. | vcenter.islanublar.net (192.168.122.66) | test | - | -
| Lateral Movement | T1021.004 | Remote Services: SSH | Linux | vCenter admin's SSH connection to the newly created Ubuntu VM goes through the vCenter EC2 host as an SSH jump box. | Benign | vCenter admin tests SSH connectivity to new Ubuntu installation using the vCenter EC2 host as an SSH jump box. | brachio (10.22.3.102) | dnedry | - | -
| Defense Evasion | T1078.003 | Valid Accounts: Local Accounts | Linux | User `test` logs into the newly created Ubuntu VM over SSH. | Benign | User `test` logs into the newly created Ubuntu VM over SSH | test (192.168.122.X) | test | - | -
| Defense Evasion | T1078.002 | Valid Accounts: Domain Accounts | Linux | User `dnedry` logs into the vCenter EC2 host over SSH. | Benign | User `dnedry` logs into the vCenter EC2 host over SSH | brachio (10.22.3.102) | dnedry | - | -
| Discovery | T1033 | System Owner/User Discovery | Linux | Newly created test user runs whoami command on the newly created Ubuntu VM. | Benign | Newly created test user runs whoami command on the newly created Ubuntu VM to verify the user context of the session. | test (192.168.122.X) | test | - | -

## Step 2 - vCenter Admin Ops: vCenter Server Management

### Voice Track

The VMware vCenter administrator conducts regular management activities on ESXi
and vCenter host infrastructure.

### Procedures

- 👻 Return to your RDP session to the jumpbox and navigate back to the Guacamole
session for the Linux workstation `hippodraco`. Open a new terminal by going to
Applications -> System -> xfce terminal.
Log into the vCenter EC2 host `brachio`
via `ssh` using the following command and credentials.

  | Destination | Username | Password
  |  - | - | -
  | brachio | dnedry | Dune-Nebula

  ```bash
  ssh dnedry@brachio.islanublar.net
  ```

- 👻 In the SSH session, run the following command to determine the version of the
hypervisor.

  ```bash
  sudo virsh version
  ```

  - ***Expected Output***

    ```text
    Compiled against library: libvirt 10.0.0
    Using library: libvirt 10.0.0
    Using API: QEMU 10.0.0
    Running hypervisor: QEMU 8.2.2
    ```

- 🕑 Record the timestamp

- 👻 Run the following command to determine the existing storage pools in the
hypervisor

  ```bash
  sudo virsh pool-list
  ```

  - ***Expected Output***

    ```text
     Name   State    Autostart
     ----------------------------
      esxi   active   yes
      iso    active   yes
    ```

- 🕑 Record the timestamp

- 👻 Within your current SSH session, log into the ESXi host via SSH using the
following command.

  ```bash
  sudo ssh -i /home/ubuntu/.ssh/esxi_autostart root@192.168.122.245
  ```

  - ***Expected Output***

    ```text
    The time and date of this login have been sent to the system logs.
    
    WARNING:
       All commands run on the ESXi shell are logged and may be included in
       support bundles. Do not provide passwords directly on the command line.
       Most tools can prompt for secrets or accept them from standard input.
    
    VMware offers supported, powerful system administration tools.  Please
    see www.vmware.com/go/sysadmintools for details.
    
    The ESXi Shell can be disabled by an administrative user. See the
    vSphere Security documentation for more information.
    [root@esxi01:~] 
    ```

- 🕑 Record the timestamp

- 👻 Run the following command to list all registered VMs and their VMIDs.

  ```bash
  vim-cmd vmsvc/getallvms
  ```

  - ***Expected Output***

    ```text
    Vmid       Name                          File                             Guest OS          Version             Annotation           
    1      vcenter01      [datastore1] vcenter01/vcenter01.vmx         other3xLinux64Guest      vmx-10    VMware vCenter Server Appliance
    11     Test Machine   [datastore1] Test Machine/Test Machine.vmx   ubuntu64Guest            vmx-20                                   
    12     backup-vm      [datastore1] backup-vm/backup-vm.vmx         ubuntu64Guest            vmx-20                                   
    2      ADDC           [datastore1] ADDC/ADDC.vmx                   windows2019srv_64Guest   vmx-20
    ```

- 🕑 Record the timestamp

- 👻 Run the following command to get a summary of the backup VM with VMID 12.

  ```bash
  vim-cmd vmsvc/get.summary 12
  ```

  - ***Expected Output***

    ```text
    Listsummary:
    (vim.vm.Summary) {
       vm = 'vim.VirtualMachine:12', 
       runtime = (vim.vm.RuntimeInfo) {
          device = <unset>, 
          host = 'vim.HostSystem:ha-host', 
          connectionState = "connected", 
          powerState = "poweredOff", 
          vmFailoverInProgress = false, 
          faultToleranceState = "notConfigured", 
          dasVmProtection = (vim.vm.RuntimeInfo.DasProtectionState) null, 
          toolsInstallerMounted = false, 
    ...
    ```

- 🕑 Record the timestamp

- 👻 Once logged into the ESXi host, run the following command to determine the
system uptime.

  ```bash
  esxcli system stats uptime get
  ```

  - ***Expected Output***

    ```text
    XXXXXXXXXX
    ```

- 👻 Run the following command to display any VMkernel observation events. Once
displayed, press `Ctrl+C` to exit the command.

  ```bash
  tail -n 10 /var/run/log/vobd.log
  ```

  - ***Expected Output***

    ```text
    2026-07-29T20:15:47.142Z In(14) vobd[524553]:  [UserLevelCorrelator] 33098170676us: [esx.audit.ssh.session.opened] SSH session was opened for 'root@192.168.122.1'.
    ```

- 🕑 Record the timestamp

- 👻 Run the following command to create a log support bundle for offline
troubleshooting.

  ```bash
  vm-support -w /vmfs/volumes/datastore1/
  ```

  - ***Expected Output***

    ```text
    20:59:13: Gathering output from /usr/lib/vmware/vm-support/bin/
    encryption-epilog20:59:13:Done.
    Please attach this file when submitting an incident report.
    To file a support incident, go to http://www.vmware.com/support/sr/sr_login.jsp
    To see the files collected, check '/vmfs/volumes/datastore1/esx-esxi01-2026-07-29--20.56-532128.tgz'
    ```

- 🕑 Record the timestamp

- Run the `exit` command repeatedly until all SSH sessions and bash terminals have
been exited. Then log out of the Linux workstation and then out of the Guacamole
session. Close the Guacamole tab when finished.

- Switch to the SSO dashboard tab and sign out.

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Defense Evasion | T1078.003 | Valid Accounts: Local Accounts | Linux | vCenter Admin logs into brachio. | Benign | Legitimate user logs into host for vCenter administration | brachio (10.22.3.102) | dnedry | - | -
| Lateral Movement | T1021.004 | Remote Services: SSH | Linux | vCenter Admin `dnedry` logs into `brachio (10.22.3.102)` over SSH | Benign | vCenter admin logs into the vCenter EC2 host over SSH. | brachio (10.22.3.102) | dnedry | - | -
| Discovery | T1082 | System Information Discovery | Linux | vCenter admin executes `virsh version`. | Benign | vCenter admin verifies the hypervisor version | brachio (10.22.3.102) | dnedry, root | - | -
| Privilege Escalation | T1548.003 | Abuse Elevation Control Mechanism: Sudo and Sudo Caching | Linux | vCenter admin uses the `sudo` command to run as `root`. | Benign | vCenter admin runs commands using `sudo` | brachio (10.22.3.102) | dnedry, root | - | -
| Discovery | T1680 | Local Storage Discovery | Linux | vCenter admin executes the `virsh pool-list` command | Benign | vCenter admin views the existing storage pools in the hypervisor | brachio (10.22.3.102) | dnedry, root | - | -
| Defense Evasion | T1078.003 | Valid Accounts: Local Accounts | Linux, ESXi | vCenter Admin SSHes into `192.168.122.245` as `root`. | Benign | Legitimate user SSHes into ESXi host as root | esxi01 (192.168.122.245) | root | - | -
| Lateral Movement | T1021.004 | Remote Services: SSH | Linux, ESXi | vCenter Admin SSHes into `192.168.122.245` as `root`. | Benign | Legitimate user SSHes into ESXi host as root | esxi01 (192.168.122.245), brachio (10.22.3.102) | dnedry, root | - | -
| Discovery | T1673 | Virtual Machine Discovery | Linux, ESXi | `root` executes `vim-cmd vmsvc/getallvms`. | Benign | vCenter admin lists all registered VMs | esxi01 (192.168.122.245) | root | - | -
| Discovery | T1673 | Virtual Machine Discovery | Linux, ESXi | `root` executes `vim-cmd vmsvc/get.summary 12`. | Benign | vCenter admin views information for the backup VM | esxi01 (192.168.122.245) | root | - | -
| Discovery | T1082 | System Information Discovery | Linux, ESXi | `root` executes `esxcli system stats uptime get`. | Benign | vCenter admin views the system uptime for the ESXi host | esxi01 (192.168.122.245) | root | - | -
| Discovery | T1654 | Log Enumeration | Linux, ESXi | `root` accesses `/var/run/log/vobd.log`. | Benign | vCenter admin displays VMkernel observation events from `/var/run/log/vobd.log` | esxi01 (192.168.122.245) | root | - | -
| Collection | T1005 | Data from Local System | Linux, ESXi | `root` executes `vm-support -w /vmfs/volumes/datastore1/vm-support-bundle`. | Benign | vCenter admin creates a log support bundle for offline troubleshooting | esxi01 (192.168.122.245) | root | - | -
