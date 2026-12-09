locals {
  # ROUND SPECIFIC
  evals-round = upper(var.category)
  name-prefix = "${lower(var.category)}-${lower(var.vendor)}"

  # DISK
  standard-disk = "gp3"

  # INSTANCE TYPE
  instance-type-extra-small = "t3.small"   #  2 vCPUS
  instance-type-small       = "t3.medium"  #  2 vCPUS
  instance-type-medium      = "t3.large"   #  2 vCPUS
  instance-type-large       = "t3.xlarge"  #  4 vCPUs
  instance-type-vcenter     = "c5.metal"   #  96 vCPUs
  instance-type-xlarge      = "t3.2xlarge" #  8 vCPUS

  # INSTANCE TYPE - PLATFORM
  instance-type-win11 = "t3.xlarge" #  4 vCPUs
  # instance-type-ubuntu-victim = "t3.large" #  2 vCPUs
  instance-type-ubuntu-victim = "t3.xlarge" #  2 vCPUs

  # DEFAULT
  username = {
    kali   = "kali"
    win    = "Administrator"
    ubuntu = "ubuntu"
  }

  # PLATFORMS
  platform = {
    sso          = "ubuntu-noble"
    web          = "ubuntu-noble"
    vcenter      = "ubuntu-noble" # base os installed
    guac         = "ubuntu-noble"
    kali         = "kali"
    redirect     = "ubuntu-noble"
    win-srv      = "windows-server"
    win11-desk   = "windows-desk"
    linux-ubuntu = "ubuntu-noble"
    postfix      = "ubuntu-noble"
    preflights   = "ubuntu-noble"
  }

  description = {
    # SERVERS - NEUTRAL
    dns      = "[NEUTRAL] Ubuntu DNS Server"
    redirect = "[NEUTRAL] Ubuntu Redirector"
    choco    = "[NEUTRAL] Ubuntu Choco Server"
    postfix  = "[NEUTRAL] Ubuntu Postfix Server"
    web-ext  = "[NEUTRAL] Ubuntu Apache Web Server"

    # SERVERS - DMZ
    web      = "[VICTIM DMZ] Ubuntu Apache Web Server"
    exchange = "[VICTIM DMZ] Windows Server Exchange Server"
    sso      = "[VICTIM DMZ] Ubuntu Noble SSO/IdP Server"
    guac     = "[VICTIM DMZ] Ubuntu Guacamole Server"

    # ON-PREM
    addc           = "[VICTIM] Windows Server AD/DC"
    file           = "[VICTIM] Windows Server File Server"
    vcenter        = "[VICTIM] vCenter Server"
    win11-desk     = "[VICTIM] Windows 11 Desktop VM"
    linux-ubuntu   = "[VICTIM] Linux Ubuntu Noble Desktop VM"
    preflights-box = "[VENDOR] Kali Preflights Desktop VM"
  }

  disk-size = {
    # SERVERS - ON-PREM
    addc-srv        = "127"
    vcenter-srv     = "512"
    web-srv         = "127"
    file-srv-disk-1 = "127"
    file-srv-disk-2 = "100"
    file-srv-disk-3 = "20"

    # SERVERS - DMZ
    mail-srv = "127"
    sso-srv  = "127"
    guac-srv = "127"

    # SERVERS - NEUTRAL
    dns      = "127"
    redirect = "30"
    postfix  = "30"

    # DESKTOPS - ON-PREM
    preflights-box = "127"
    win11-desk     = "127"
    ubuntu-desk    = "127"

    kali           = "30"
    win-jumpbox    = "127"
    traffic-mirror = "30"
  }

  # IAM ROLES
  roles = {
    # default cloudwatch role
    cwagent-policy         = "CloudWatchAgentServerRole"
    cwagent-policy-vcenter = "vCenterCloudWatchAgentServerRole" # attached to vCenter & vCenter VMs
  }
}
