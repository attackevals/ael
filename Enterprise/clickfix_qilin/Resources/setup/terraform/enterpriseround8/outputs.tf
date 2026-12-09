output "vpn" {
  value = {
    endpoint_id : module.openvpn-client.vpn_endpoint_id,
    security_group_id : module.openvpn-client.vpn_security_group_id,
    dns_name : module.openvpn-client.vpn_dns_name,
    client_cert : module.openvpn-client.vpn_client_cert,
    client_key : nonsensitive(module.openvpn-client.vpn_client_key),
    server_cert : module.openvpn-client.vpn_server_cert,
    server_key : nonsensitive(module.openvpn-client.vpn_server_key),
    ca_cert : module.openvpn-client.vpn_ca_cert,
    ca_key : nonsensitive(module.openvpn-client.vpn_ca_key),
  }
}

# output cert and key separately to simplify redirecting to file
# used to generate vpn profiles
output "cacert" {
  value = module.openvpn-client.vpn_ca_cert
}

output "cakey" {
  value = nonsensitive(module.openvpn-client.vpn_ca_key)
}

output "endpointid" {
  value = module.openvpn-client.vpn_endpoint_id
}

output "default_tags" {
  value = module.defaults.tags
}

output "settings" {
  value = {
    enable_cloud       = local.enable_cloud
    enable_protections = local.enable_protections
  }
}

output "vpn_connections_info" {
  value = "https://us-east-1.console.aws.amazon.com/cloudwatch/home?region=us-east-1#logsV2:log-groups/log-group/%2Faws%2Fvpn%2F${local.name-prefix}%2Flogs/log-events/vpn-usage"
}

## Get all hosts
## terraform plan/apply must be run twice to populate
data "aws_instances" "range" {
  filter {
    name   = "tag:Name"
    values = ["${local.name-prefix}*"]
  }
  instance_state_names = ["running", "stopped", "pending", "shutting-down", "stopping"]
}

data "aws_instance" "range" {
  for_each    = toset(data.aws_instances.range.ids)
  instance_id = each.value
}

output "debug_instances" {
  value = length(data.aws_instances.range)
}

output "debug_instance" {
  value = length(data.aws_instance.range)
}

# Machine names
output "range_machines" {
  value = sort([
    for ec2 in data.aws_instance.range :
    join("", [replace(ec2.tags["Name"], "${local.name-prefix}-", "module."), ".aws_instance.main"])
  ])
  depends_on = [module.openvpn-client]
}

# Hostnames + IPs
output "range_hosts" {
  value = {
    for ec2 in data.aws_instance.range :
    join("-", [replace(ec2.tags["Name"], "${local.name-prefix}-", ""), ec2.tags["Hostname"]]) => ec2.private_ip
  }
  depends_on = [module.openvpn-client]
}

# RDP output must be list of lists like [ [name, ip], ... ] for rdp profile generation
output "rdp_data" {
  value = [
    for name, ip in {
      for ec2 in data.aws_instance.range :
      join("-", [replace(ec2.tags["Name"], "${local.name-prefix}-", ""), ec2.tags["Hostname"]]) => ec2.private_ip
    } :
    [name, ip]
  ]
  depends_on = [module.openvpn-client]
}

output "detections_role_arn" {
  description = "ARN of the Detections cross-account snapshot role"
  value       = aws_iam_role.detections_cross_account_role.arn
}

output "clevergirl-red-infrastructure-json" {
  value = { "${var.vendor}" = [
    {
      scenario    = "Protections Preflight Guide"
      vendor_name = var.vendor
      # aws_account_id      = local.detections-cloud-account-id
      victim_s3_bucket = {
        region      = var.aws-region
        name        = "${local.name-prefix}-protections-storage"
        description = "Victim aws S3 bucket"
      }
    },
    {
      "scenario" : "Clever Girl Scenario"
      "vendor_name" : var.vendor
    },
  ] }
}

output "magicword-red-infrastructure-json" {
  value = { "${var.vendor}" = [
    {
      scenario    = "Protections Preflight Guide"
      vendor_name = var.vendor
      # aws_account_id      = local.detections-cloud-account-id
      victim_s3_bucket = {
        region      = var.aws-region
        name        = "${local.name-prefix}-protections-storage"
        description = "Victim aws S3 bucket"
      }
    },
    {
      "scenario" : "Magic Word Scenario"
      "vendor_name" : var.vendor
    },
  ] }
}
