locals {
  scope = {
    victim   = "victim"
    internal = "internal"
    vendor   = "vendor"
    attacker = "red" # Attacker resources
  }

  context = {
    detections  = "detections"
    protections = "protections"
    cloud       = "cloud"
    support     = "support" # DNS, redirectors, etc.
    neutral     = "gray"    # e.g., external benevolent
    vendor      = "vendor"
    attacker    = "red" # Attacker resources
  }

  # TAGS
  victim-tags   = merge(module.defaults.tags, { Scope : "victim" })   # Vendor has visibility
  internal-tags = merge(module.defaults.tags, { Scope : "internal" }) # Vendor lacks visibility
  support-tags  = merge(local.internal-tags, { Context : "support" })
  neutral-tags  = merge(local.internal-tags, { Context : "neutral" })
  vendor-tags   = merge(module.defaults.tags, { Scope : "vendor" }, { Context : "vendor" })

  detections-tags        = merge(local.victim-tags, { Context : "detections" })
  detections-cloud-tags  = merge(local.victim-tags, { Context : "cloud" })
  protections-tags       = merge(local.victim-tags, { Context : "protections" })
  protections-cloud-tags = merge(local.victim-tags, { Context : "cloud" })

  machine-names = {
    # VICTIM - SERVERS
    addc-srv1    = "addc-srv1"
    file-srv1    = "file-srv1"
    vcenter-srv1 = "vcenter-srv1"
    web-srv1     = "web-srv1"
    web-srv2     = "web-srv2"

    # VICTIM - DESKTOPS
    win11-desk1     = "win11-desk1"
    win11-desk2     = "win11-desk2"
    win11-desk3     = "win11-desk3"
    win11-desk4     = "win11-desk4"
    ubuntu-desk1    = "ubuntu-desk1"
    preflights-box1 = "preflights-box1"

    # DMZ
    exchange-srv1 = "exchange-srv1"
    sso-srv1      = "sso-srv1"
    guac-srv1     = "guac-srv1"

    # VICTIM - CLOUD
    wekan-srv1   = "wekan-srv1"
    gitlab-srv1  = "gitlab-srv1"
    airbyte-srv1 = "airbyte-srv1"

    # NEUTRAL
    dns-srv1     = "dns-srv1"
    choco-srv1   = "choco-srv1"
    postfix-srv1 = "postfix-srv1"
    postfix-srv2 = "postfix-srv2"
    postfix-srv3 = "postfix-srv3"
    postfix-srv4 = "postfix-srv4"
    redirect1    = "redirect-srv1"
    redirect2    = "redirect-srv2"
    redirect3    = "redirect-srv3"
    redirect4    = "redirect-srv4"
    kali1        = "kali1"
    win-jumpbox1 = "win-jumpbox1"
    win-jumpbox2 = "win-jumpbox2"
  }
}
