---
tags: [infrastructure, enterprise2026, ansible, setup, vcenter]
---

# vCenter Configuration

## Contents

1. [Overview](#overview)
   - [Installer versions](#installer-versions)
   - [Topology](#topology)
2. [Building the base image (manual, one-time)](#building-the-base-image-manual-one-time)
   - [Prerequisites](#prerequisites)
   - [Part 1: Nested ESXi on EC2](#part-1-nested-esxi-on-ec2)
   - [Part 2: Deploy the vCenter Server Appliance](#part-2-deploy-the-vcenter-server-appliance)
3. [Per-range configuration (Ansible)](#per-range-configuration-ansible)
4. [Operations](#operations)
   - [Power on/off](#power-onoff)
   - [vpostgres replication-slot fix](#vpostgres-replication-slot-fix)
   - [Uploading images to ESXi](#uploading-images-to-esxi)
   - [Expanding the datastore](#expanding-the-datastore)
   - [virsh quick reference](#virsh-quick-reference)
5. [Workloads](#workloads)
   - [Windows Server 2025 VM from a VMDK](#windows-server-2025-vm-from-a-vmdk)
   - [SMB backup VM](#smb-backup-vm)

---

## Overview

### Installer versions

vCenter was installed using the following installer versions:
* VMware-VCSA-all-8.0.2-22385739.iso
* VMware-VMvisor-Installer-8.0-20513097.x86_64.iso

### Topology

ESXi runs nested as a libvirt/KVM guest on a bare-metal EC2 host (`c5.metal`). The vCenter Server Appliance (VCSA) runs as a VM on that ESXi host. The built host was saved as a self-owned AMI (`pin_esxi_vcenter` in `terraform/<range>/amis.tf`), and each range deploys from that AMI.

```
EC2 host (c5.metal, Ubuntu)              inventory group: linux_vcenter
└── libvirt default network  virbr0  192.168.122.0/24  (dnsmasq @ 192.168.122.1)
    └── esxi01 (libvirt domain)          192.168.122.245
        └── vCenter VCSA (VMID 1)        192.168.122.66   datastore: datastore1
```

The fixed IPs, VMID, datastore, and bootstrap credentials are in `playbooks/vars/vcenter.yml`. The playbooks expect these values, so the base image has to match them.

---

## Building the base image (manual, one-time)

These steps produce the AMI. They don't need to be repeated per range.

### Prerequisites

- AWS EC2 bare-metal instance with:
  - RAM: 32 GB+ for the ESXi VM
  - Storage: 250 GB+ free disk space
  - vCPUs: 8+ cores
- ESXi and VCSA ISOs in S3 (see [Installer versions](#installer-versions))

### Part 1: Nested ESXi on EC2

#### Step 1: Install the AWS CLI

```bash
sudo apt update
sudo apt install unzip -y
curl "https://awscli.amazonaws.com/awscli-exe-linux-x86_64.zip" -o "awscliv2.zip"
unzip awscliv2.zip
sudo ./aws/install
aws --version
```

#### Step 2: Download the ISOs from S3

```bash
aws s3 cp s3://<bucket>/<ESXi installer ISO> .
aws s3 cp s3://<bucket>/<VCSA ISO> .
```

#### Step 3: Install KVM and virtualization tools

```bash
sudo apt install -y qemu-kvm libvirt-daemon-system libvirt-clients bridge-utils \
  virt-manager virtinst virt-viewer libosinfo-bin cpu-checker

# Add user to virtualization groups
sudo usermod -aG libvirt,kvm $USER
```

> [!IMPORTANT]
> Log out and back in (or reboot) for the group membership to take effect.

#### Step 4: Verify nested virtualization

```bash
sudo systemctl status libvirtd

cat /sys/module/kvm_intel/parameters/nested   # expected: Y
kvm-ok                                        # expected: "KVM acceleration can be used"
```

If nested virtualization shows `N`:

```bash
echo "options kvm_intel nested=1" | sudo tee /etc/modprobe.d/kvm.conf
sudo modprobe -r kvm_intel
sudo modprobe kvm_intel
```

#### Step 5: Prepare storage and ISOs

```bash
sudo mkdir -p /var/lib/libvirt/images/esxi
sudo mkdir -p /var/lib/libvirt/images/iso

sudo mv ~/<ESXi installer ISO> /var/lib/libvirt/images/iso/
sudo mv ~/<VCSA ISO> /var/lib/libvirt/images/iso/

sudo chown libvirt-qemu:kvm /var/lib/libvirt/images/esxi
sudo chown libvirt-qemu:kvm /var/lib/libvirt/images/iso/*.iso
```

#### Step 6: Create the ESXi VM

```bash
sudo virt-install \
  --name esxi01 \
  --memory 32768 \
  --vcpus 8,maxvcpus=16 \
  --cpu host-passthrough \
  --disk path=/var/lib/libvirt/images/esxi/esxi01-os.qcow2,size=32,format=qcow2,bus=sata,cache=none \
  --disk path=/var/lib/libvirt/images/esxi/esxi01-datastore.qcow2,size=200,format=qcow2,bus=sata,cache=none \
  --network network=default,model=e1000e \
  --graphics vnc,listen=0.0.0.0,port=5901 \
  --cdrom /var/lib/libvirt/images/iso/<ESXi installer ISO> \
  --os-variant generic \
  --noautoconsole \
  --video qxl
```

- **Memory:** 32 GB. Adjust this to the RAM available.
- **Disks:** 32 GB for the ESXi OS and 200 GB for the datastore.
- **Network:** ESXi 8.0 requires the `e1000e` model.
- **VNC:** port 5901.

The libvirt domain name `esxi01` must match `esxi_libvirt_domain` in `playbooks/vars/vcenter.yml`.

#### Step 7: Install ESXi through the VNC console

From your local machine, open a tunnel and connect a VNC viewer (for example RealVNC on Windows) to `localhost:5901`:

```bash
ssh -L 5901:localhost:5901 -i <key>.pem ubuntu@<EC2_IP>
```

In the installer:

1. Wait for the installer to boot (about 2 minutes).
2. Press **Enter** at "Welcome to VMware ESXi".
3. Press **F11** to accept the EULA.
4. Select the **32 GB** disk. Pick the OS disk, not the datastore disk.
5. Select the keyboard layout (US Default).
6. Set the root password.
7. Press **F11** to confirm the installation and wait 5–10 minutes.
8. Press **Enter** to reboot.

After the reboot, start the VM if it isn't running:

```bash
virsh start esxi01
virsh list --all
```

#### Step 8: Enable SSH in ESXi (DCUI)

Reconnect to VNC (`localhost:5901`) and note the DHCP-assigned IP shown on screen.

> [!NOTE]
> The playbooks expect ESXi at `192.168.122.245` (`esxi_ip`). Make sure the ESXi VM gets that address, either with a static IP in the DCUI or a DHCP reservation on the libvirt `default` network.

1. Press **F2** and log in as root.
2. Go to **Troubleshooting Options**.
3. Enable **ESXi Shell**, then enable **SSH**.
4. Press **Esc** to exit.

#### Step 9: Open the ESXi Host Client

```bash
ssh -L 8443:<ESXi_IP>:443 -i <key>.pem ubuntu@<EC2_IP>
```

Browse to `https://localhost:8443`, accept the self-signed certificate, and log in as `root` with the ESXi root password.

#### Step 10: Verify the datastore

If **Storage** shows no datastore:

1. **Storage → Datastores → New datastore → Create new VMFS datastore → Next**.
2. Name it `datastore1`. This must match `esxi_datastore`.
3. Select the 200 GB disk, then **Next → Finish**.

The datastore should show about 198 GB free.

### Part 2: Deploy the vCenter Server Appliance

#### Step 1: Mount the VCSA ISO

```bash
sudo mkdir -p /mnt/vcsa
sudo mount -o loop /var/lib/libvirt/images/iso/<VCSA ISO> /mnt/vcsa
ls /mnt/vcsa   # expect vcsa-cli-installer, vcsa-ui-installer, vcsa/
```

The message `WARNING: source write-protected, mounted read-only` is normal for an ISO.

#### Step 2: Create the deployment config

The appliance IP must be `192.168.122.66` to match `vcenter_ip`.

```bash
cat > ~/vcsa-deploy.json << 'EOF'
{
    "__version": "2.13.0",
    "new_vcsa": {
        "esxi": {
            "hostname": "<ESXI IP ADDRESS>",
            "username": "root",
            "password": "<ESXI ROOT PASSWORD>",
            "deployment_network": "VM Network",
            "datastore": "datastore1"
        },
        "appliance": {
            "thin_disk_mode": true,
            "deployment_option": "small",
            "name": "vcenter01"
        },
        "network": {
            "ip_family": "ipv4",
            "mode": "static",
            "ip": "192.168.122.66",
            "prefix": "24",
            "gateway": "192.168.122.1",
            "dns_servers": ["192.168.122.1"],
            "system_name": "<DESIRED HOSTNAME>"
        },
        "os": {
            "password": "<VCENTER ROOT PASSWORD>",
            "ssh_enable": true,
            "time_tools_sync": true
        },
        "sso": {
            "password": "<VCENTER ROOT PASSWORD>",
            "domain_name": "vsphere.local"
        }
    },
    "ceip": {
        "settings": {
            "ceip_enabled": false
        }
    }
}
EOF
```

#### Step 3: Run the installer

```bash
cd /mnt/vcsa/vcsa-cli-installer/lin64/
sudo ./vcsa-deploy install \
  --accept-eula \
  --no-ssl-certificate-verification \
  --verbose \
  ~/vcsa-deploy.json
```

Deployment takes 40–60 minutes. A successful run ends with:

```
[SUCCEEDED] Successfully executed Task 'Deploying vCenter Server Appliance'
...
vCenter Server deployment completed successfully
```

Note the IP address in the output. You can also find it on the VM's **Summary** tab in the ESXi Host Client.

#### Step 4: Open the vSphere Client

On your local machine (not the EC2 instance), add the vCenter hostname to your hosts file:

- Mac/Linux: `/etc/hosts`
- Windows: `C:\Windows\System32\drivers\etc\hosts`

```
127.0.0.1   ip-<IPADDRESS>.ec2.internal
```

Replace `ip-<IPADDRESS>.ec2.internal` with the vCenter hostname. Then open a tunnel:

```bash
sudo ssh -L 443:<VCENTER_IP>:443 -i <key>.pem ubuntu@<EC2_PUBLIC_IP>
```

Browse to `https://ip-<IPADDRESS>.ec2.internal` and log in as `administrator@vsphere.local` with the SSO password from `vcsa-deploy.json`.

Once a range is configured, the port forwarding playbook exposes the vSphere Client directly on the EC2 host's port 443 (see [Per-range configuration](#per-range-configuration-ansible)), so you don't need the tunnel.

#### Step 5: Add the ESXi host to vCenter

If no datacenter exists:

1. **Menu → Hosts and Clusters**.
2. Right-click **vcenter01** (the root) → **New Datacenter…**, name it `Datacenter`, and click **OK**.

Then:

1. Right-click the datacenter → **Add Host…**.
2. Enter the ESXi IP and root credentials, then accept the SSL certificate.
3. Under **Host Lifecycle**, uncheck **Manage host with an image**.
4. The ESXi IP should now appear under **Hosts and Clusters**.

---

## Per-range configuration (Ansible)

Run the Make and Ansible commands below from the `ansible/` directory.

Configure a range that was deployed from the AMI with:

```bash
make configure-vcenter V=<range>
```

This target runs the playbooks below in order. `playbooks/scenario/_deploy.yml` imports the same playbooks in the same order. The first five playbooks target `linux_vcenter`; `vcenter-staging.yml` targets only hosts in both `linux_vcenter` and `detections` (`linux_vcenter:&detections`). All six target the EC2 host; some connect to ESXi or vCenter over SSH across `virbr0`.

### 1. `vcenter.yml`: ESXi/vCenter autostart

- Installs the libvirt packages and makes sure the `esxi01` domain is running, with `virsh autostart` set so that it boots with the host.
- Creates an RSA keypair `~ubuntu/.ssh/esxi_autostart`. The first time, it uses `sshpass` with the ESXi root password to add the public key to ESXi `/etc/ssh/keys-root/authorized_keys`. After that it confirms that key-based SSH works.
- Turns on ESXi SSH at boot (`chkconfig SSH on`).
- Powers on the vCenter VM (`vim-cmd vmsvc/power.on 1`) and adds an ESXi autostart entry for it (`PowerOn`, `guestShutdown`, wait for heartbeat).
- Runs `/sbin/auto-backup.sh` so that the ESXi config changes survive a reboot.

### 2. `vcenter-port-forwarding.yml`: exposing the UIs

- Installs `iptables-persistent`/`netfilter-persistent` without interactive prompts.
- Adds the `disable-offload.service` systemd unit, which turns off NIC offloads on `enp125s0`. Without it, forwarded TLS traffic gets corrupted.
- Turns on `net.ipv4.ip_forward` in `/etc/sysctl.d/99-vcenter-fwd.conf`.
- Adds DNAT, FORWARD, and hairpin MASQUERADE rules (each tagged with a `vcenter-fwd:` comment) and saves them:

| EC2 host port | Destination     | Purpose                     |
|---------------|-----------------|-----------------------------|
| 443           | vCenter `:443`  | vSphere Client              |
| 5480          | vCenter `:5480` | VAMI (appliance management) |
| 9443          | ESXi `:443`     | ESXi host client            |

### 3. `vcenter-dns.yml`: name resolution

vCenter's PNID is `vcenter.<domain_dns_domain_name>` and ESXi is `esxi01.<domain>`.

- Adds both names to the EC2 host's `/etc/hosts` and sends SIGHUP to the libvirt dnsmasq (`virbr0`) so that it picks them up.
- Adds `dns-host` records to the libvirt `default` network (`virsh net-update ... --live --config`).
- Checks that forward and reverse lookups for vCenter work against `192.168.122.1`.

The libvirt network-XML template (`playbooks/files/vcenter/libvirt-default-network.xml.j2`) and the AD forwarder tasks are currently commented out.

### 4. `vcenter-sso.yml`: AD identity source

Over password SSH to `root@vcenter`, this playbook uses `/opt/vmware/bin/sso-config.sh` to:

- Remove any identity source other than the range's domain, `vsphere.local`, and `localos`.
- Add the range's AD as an `adldap` identity source:
  - URL: `ldap://<range subnet>.100:389` (plain LDAP)
  - Base DN for users and groups: `CN=Users,DC=...`
  - Bind account: `vcenter@<domain>`
- Make AD the default identity source, then print the final list.

Requirements:
- The AD account `vcenter@<domain>` must already exist with the password set in `vcenter_root_password`.
- Root's login shell on the VCSA must be bash. If it isn't, run `chsh -s /bin/bash root` on the appliance.

### 5. `vcenter-ssh.yml`: key-based SSH to the VCSA

- Installs `sshfs`, creates the ed25519 key `~ubuntu/.ssh/vcenter_sshfs`, and the first time adds it to the appliance's `/root/.ssh/authorized_keys`.
- Adds a `Host vcenter` entry to `/root/.ssh/config`.
- `fix-vcenter-postgres-replslot.yml` needs this key.

### 6. `vcenter-staging.yml`: access notes

Copies `playbooks/files/vcenter/vcenter_access_instructions.md` to `/home/jhammond/` on detections ranges only (`linux_vcenter:&detections`).

---

## Operations

### Power on/off

| Task | Command |
|---|---|
| Power vCenter on (also takes ESXi out of maintenance mode) | `make vcenter-on V=<range>` |
| Power vCenter off and wait for "Powered off" | `make vcenter-off V=<range>` |

### vpostgres replication-slot fix

| Task | Command |
|---|---|
| Detect only (dry run) | `make check-vcenter-postgres-replslot V=<range>` |
| Fix | `make fix-vcenter-postgres-replslot V=<range>` |

Symptom: the vSphere Client shows "No healthy upstream", because `vmware-vpostgres` won't start after `PANIC: replication slot file "pg_replslot/<name>/state" has wrong magic number`.

The playbook only takes action when vpostgres is down **and** that PANIC appears in the log. When both are true, it:

1. Stops vpostgres.
2. Moves the bad slot(s) and `pg_logical/replorigin_checkpoint` to `/storage/core/backup/<timestamp>/`.
3. Restarts vpostgres, retrying if another slot PANICs.
4. Starts vpxd and then all services, and runs a health check.

Take a snapshot of the vCenter VM before running it. To reboot the appliance and check health again after remediation, run the playbook directly with `verify_reboot=true` (replace `<range>` with your range name):

```bash
ansible-playbook -v -i "inventory/<range>.yml" \
  -e "range_name=<range> ansible_ssh_private_key_file=../terraform/<range>/aws1 verify_reboot=true" \
  playbooks/scenario/fix-vcenter-postgres-replslot.yml
```

The reboot check runs only on hosts remediated during this invocation.

### Uploading images to ESXi

```bash
ansible-playbook -i <inventory> playbooks/scenario/vcenter-upload.yml -e vm_s3_key=<key>
```

`vcenter-upload.yml` was used to stream VMs, including of the environment's domain controller, from S3 to the vCenter instance. It skips the upload if the sizes already match and checks the size afterwards. It is not part of a `make` target.

### Expanding the datastore

1. Shut down the ESXi VM:
   ```bash
   sudo virsh shutdown esxi01
   ```
2. Check that the host filesystem has free space:
   ```bash
   df -h /var/lib/libvirt/images/esxi
   ```
3. Grow the datastore disk. This example adds 200 GB:
   ```bash
   sudo qemu-img resize /var/lib/libvirt/images/esxi/esxi01-datastore.qcow2 +200G
   sudo qemu-img info /var/lib/libvirt/images/esxi/esxi01-datastore.qcow2   # virtual size shows the new total
   ```
4. Start ESXi again and wait for vSphere to come back up:
   ```bash
   sudo virsh start esxi01
   ```
5. In vSphere, go to **Host → Configure → Storage Adapters → Rescan Storage** and tick both boxes. The QEMU HARDDISK under **Storage Devices** should show the new capacity.
6. Go to **Storage → datastore → Configure → General → Increase Capacity**, pick the same device, and use the new free space.

### virsh quick reference

```bash
virsh list --all                                    # Show all VMs
virsh start esxi01                                  # Start VM
virsh shutdown esxi01                               # Graceful shutdown
virsh destroy esxi01                                # Force stop
virsh undefine esxi01 --nvram --remove-all-storage  # Complete removal (destructive)
```

---

## Workloads

### Windows Server 2025 VM from a VMDK

This assumes the `.vmdk` is already in the datastore (see [Uploading images to ESXi](#uploading-images-to-esxi)).

1. SSH to the EC2 host, then to ESXi. The ESXi root password is `esxi_root_password` in `playbooks/vars/vcenter.yml`. You can also use the `esxi_autostart` key on a configured range.
   ```bash
   ssh -i aws1.pem ubuntu@<EC2_IP>
   ssh root@192.168.122.245
   ```
2. Convert the disk to a thin ESXi disk:
   ```bash
   cd /vmfs/volumes/datastore1/templates
   vmkfstools -i <VMDK_FILE_NAME>.vmdk -d thin <VMDK_FILE_NAME>-esxi.vmdk
   ```
3. In the vSphere Client, expand **vcenter → Datacenter**, right-click the ESXi host, and select **New Virtual Machine**.
4. Create the VM:
   - **Creation type:** Create a new virtual machine
   - **Name / folder / compute resource / storage:** as normal
   - **Compatibility:** ESXi 8.0 and later
   - **Guest OS:** Windows, Microsoft Windows Server 2022 (64-bit)
5. On **Customize Hardware**:
   - Remove the default new hard disk (**⋮ → Remove device**).
   - **Add New Device → Existing Hard Disk**, browse to `*-esxi.vmdk`, and click **OK**.
   - **SCSI controller:** LSI Logic SAS
   - **Other hardware:** 2+ vCPU, 8+ GB RAM, VMXNET3 NIC on your port group
6. On **VM Options → Boot Options**, confirm **Firmware** is **EFI**.
7. Click **Next → Finish**, wait a minute, and power on the VM.

### SMB backup VM

An Ubuntu VM on ESXi that serves an SMB share as a backup target for the VCSA.

#### Phase 1: Create the VM

1. Right-click the cluster or host → **New Virtual Machine → Create a new virtual machine**.
   - **Name:** `ubuntu-backup` (or similar)
   - **Compute resource / storage:** your host / datastore
   - **Compatibility:** ESXi 8.0 U2 and later (hardware version 21)
   - **Guest OS:** Linux → Ubuntu Linux (64-bit)
2. On **Customize Hardware**:
   - **CPU:** 2 vCPU
   - **Memory:** 4 GB
   - **Hard disk:** 60 GB, thin-provisioned (one disk for the OS and the backups)
   - **SCSI controller:** VMware Paravirtual
   - **CD/DVD drive:** Datastore ISO File → `ISOs/ubuntu-24.04.1-live-server-amd64.iso`, with **Connect At Power On** ticked
3. On **VM Options → Boot Options**, set **Firmware** to **EFI**. Secure Boot is optional.
4. Click **Finish**.

#### Phase 2: Install Ubuntu

Power on the VM, open the Web Console, and go through the installer:

- **Language, keyboard:** defaults
- **Installation type:** Ubuntu Server (minimized is fine)
- **Network:** set a static IP, or note the DHCP one. You need it for the SMB path later.
- **Storage:** use the entire disk with the default LVM layout
- **Profile:** create a user (for example `admin`) and set the hostname
- **SSH:** tick **Install OpenSSH server**
- Skip the featured server snaps.

After the install reboots, untick **Connected** on the CD/DVD drive in **Edit Settings** so the installer doesn't mount again.

#### Phase 3: Configure Samba

SSH in to the VM, then run:

```bash
sudo apt update && sudo apt upgrade -y
sudo apt install -y open-vm-tools samba
sudo mkdir -p /srv/vcsa-backup
sudo useradd -r -s /usr/sbin/nologin vcsabackup
sudo smbpasswd -a vcsabackup        # set a strong password and save it
sudo smbpasswd -e vcsabackup
sudo chown -R vcsabackup:vcsabackup /srv/vcsa-backup
sudo chmod 770 /srv/vcsa-backup
```

Edit `/etc/samba/smb.conf`. In `[global]`, add or confirm:

```ini
   server min protocol = SMB2_10
   server signing = auto
```

At the bottom of the file, add the share:

```ini
[vcsa-backup]
   path = /srv/vcsa-backup
   browseable = no
   read only = no
   guest ok = no
   valid users = vcsabackup
   force user = vcsabackup
   create mask = 0660
   directory mask = 0770
```

Validate the config, restart and enable the services, and test the share:

```bash
sudo testparm
sudo systemctl restart smbd nmbd
sudo systemctl enable smbd nmbd
smbclient -L //localhost -U vcsabackup
```
