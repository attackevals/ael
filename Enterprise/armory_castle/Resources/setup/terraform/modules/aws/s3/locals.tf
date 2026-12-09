locals {

  vendor-uuid = md5(var.name-prefix)

  # Tags
  victim-det-tags   = merge(var.tags, { Scope : "victim" }, { Context : "detections" })
  victim-prot-tags  = merge(var.tags, { Scope : "victim" }, { Context : "protections" })
  victim-cloud-tags = merge(var.tags, { Scope : "victim" }, { Context : "cloud" })
  attacker-tags     = merge(var.tags, { Scope : "red", Context : "red" })
}
