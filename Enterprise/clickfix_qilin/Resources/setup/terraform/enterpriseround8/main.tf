## resource group
module "defaults" {
  source      = "../modules/aws/defaults"
  name        = local.name-prefix
  category    = var.category
  charge_code = var.charge-code
  created     = tostring(try(timestamp()))
  description = local.evals-round
  environment = var.environment
  owner       = local.evals-round
  performer   = local.name-prefix
  provisioner = "terraform"
  region      = var.aws-region
  shutdown_ok = var.shutdown_ok
  updated     = tostring(try(timestamp()))
  vendor      = var.vendor
}

## ssh keys
resource "aws_key_pair" "ssh-key-pair" {
  key_name   = local.name-prefix
  public_key = file(var.ssh_public_key_path)
  tags       = merge(module.defaults.tags, { Name : "${local.name-prefix}-ssh-key-pair" })
  lifecycle { ignore_changes = [tags, tags_all] }
}

# [onprem/preflights] vendor validation
resource "aws_key_pair" "ssh-key-pair-vendor" {
  key_name   = "${local.name-prefix}-vendor"
  public_key = file(basename(var.ssh_public_key_path_vendor))
  tags       = merge(module.defaults.tags, { Name : "${local.name-prefix}-ssh-key-pair-vendor" })
  lifecycle { ignore_changes = [tags, tags_all] }
}

data "aws_caller_identity" "default" {}
