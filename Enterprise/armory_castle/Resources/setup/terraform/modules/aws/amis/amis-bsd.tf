# OPNSense Firewall
data "aws_ami" "opnsense" {
  most_recent = true
  owners      = [local.owners.freebsd-opnsense]
  filter {
    name   = "name"
    values = [local.name_query.freebsd-opnsense]
  }
  filter {
    name   = "architecture"
    values = ["x86_64"]
  }
  filter {
    name   = "virtualization-type"
    values = ["hvm"]
  }
}

########################################################################################################################
# Outputs

output "freebsd-opnsense" {
  value = coalesce(var.pin_freebsd_opnsense, data.aws_ami.opnsense.id)
}
