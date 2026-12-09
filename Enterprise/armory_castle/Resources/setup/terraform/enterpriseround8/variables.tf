# Terraform variables
variable "aws-bucket-name" {
  type        = string
  description = "Name of S3 bucket for managing Terraform state across vendor ranges"
}

variable "aws-shared-credentials" {
  type        = list(string)
  description = "AWS credentials to use with Terraform"
  default     = ["~/.aws/credentials"]
}

variable "aws-region" {
  type        = string
  description = "AWS region to use, (default: us-east-1)"
  default     = "us-east-1"
}

variable "aws-region-az" {
  type        = string
  description = "AWS availability zone to use, (default: us-east-1a)"
  default     = "us-east-1a"
}

variable "category" {
  type        = string
  description = "Category of resource group (used for ansible automation)"
}

variable "charge-code" {
  type        = string
  description = "Charge code for current evaluation"
}

variable "cloud-account-management-id" {
  type        = string
  description = "12-digit AWS Account ID for the cloud management (parent) account"
}

variable "cross-account-role-name" {
  type        = string
  description = "IAM Role name to enable cross-account management of resources in the Detections or Protections accounts"
  default     = "CrossAccountSnapshotRole"
}

variable "domain_name_detections" {
  type        = string
  description = "Domain name for detections"
}

variable "domain_tld_detections" {
  type        = string
  description = "Domain tld for detections"
}

variable "domain_name_protections" {
  type        = string
  description = "Domain name for protections"
}

variable "domain_tld_protections" {
  type        = string
  description = "Domain tld for protections"
}

variable "environment" {
  type        = string
  description = "(Optional) Environment tag of resource group"
  validation {
    condition     = contains(["Production", "Development"], var.environment)
    error_message = "Valid values: Production, Development."
  }
  default = "Development"
}

variable "shutdown_ok" {
  type        = string
  description = "Whether the resource can be safely disabled or shutdown"
  default     = "vendor-schedule"
}

variable "vendor" {
  type        = string
  description = "Name of vendor to associate to range"
}

#####################################################################################
# ad/exchange
#####################################################################################
# variable "win_domain_name" {
#   type        = string
#   description = "Domain name for AD, e.g. reddev.org"
# }
#
# variable "win_netbios_name" {
#   type        = string
#   description = "Netbios name for AD, e.g. reddev"
# }

#####################################################################################
# default credentials
#####################################################################################

# SSH keys for linux systems
variable "ssh_public_key_path" {
  type        = string
  description = "Path to SSH public key to use for Linux ssh systems (public and private key must be matching pair)"
}

variable "ssh_private_key_path" {
  type        = string
  description = "Path to SSH private key to use for Linux ssh systems (public and private key must be matching pair)"
}

# SSH key for Preflights box
variable "ssh_public_key_path_vendor" {
  type        = string
  description = "Path to SSH public key to use for preflights Linux box (public and private key must be matching pair)"
}

variable "ssh_private_key_path_vendor" {
  type        = string
  description = "Path to SSH private key to use for preflights Linux box (public and private key must be matching pair)"
}

variable "admin_username" {
  type        = string
  description = "Default username for Windows Server administrators"
}

variable "admin_password" {
  type        = string
  description = "Default password for Windows Server administrators"
}
