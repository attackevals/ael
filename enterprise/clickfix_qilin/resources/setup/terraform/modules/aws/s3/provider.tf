# 1. (aws.default) is our default account/provider
# 2. (aws.cloud) is our secondary account/provider, emulating the victim cloud account environment.
# The aws.cloud account is accessed by using an assumed role from the primary account.

# 1. Configure default account AWS Provider
# provider "aws" {
#   alias                    = "default"
#   profile                  = "evals"
#   shared_credentials_files = var.aws-shared-credentials
#   region                   = var.aws-region
# }

# # 2. Configure secondary providers
# provider "aws" {
#   alias                    = "cloud-detections"
#   profile                  = "evals"
#   region                   = var.aws-region
#   shared_credentials_files = var.aws-shared-credentials
#   assume_role {
#     role_arn     = "arn:aws:iam::${var.cloud-account-management-id}:role/CrossAccountAccess"
#     session_name = "terraform-${var.vendor}-detections-mgmt"
#   }
#   assume_role {
#     role_arn     = "arn:aws:iam::${var.cloud-account-detections-id}:role/CrossAccountAccess"
#     session_name = "terraform-${var.vendor}-detections"
#   }
# }
#
# provider "aws" {
#   alias                    = "cloud-protections"
#   profile                  = "evals"
#   region                   = var.aws-region
#   shared_credentials_files = var.aws-shared-credentials
#   assume_role {
#     role_arn     = "arn:aws:iam::${var.cloud-account-management-id}:role/CrossAccountAccess"
#     session_name = "terraform-${var.vendor}-protections-mgmt"
#   }
#   assume_role {
#     role_arn     = "arn:aws:iam::${var.cloud-account-detections-id}:role/CrossAccountAccess"
#     session_name = "terraform-${var.vendor}-protections"
#   }
# }

terraform {
  required_providers {
    aws = {
      source                = "hashicorp/aws"
      version               = "~> 6.45.0"
      configuration_aliases = [aws.default, aws.cloud-detections, aws.cloud-protections]
    }
  }
}
