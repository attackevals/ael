# ----------------------------------------------------------------------------------------------------------------------
# aws.default is the provider for the main account (on-prem emulation)
# aws.cloud is the provider for the cloud account, which creates two AWS child accounts (cloud emulation)
# ----------------------------------------------------------------------------------------------------------------------
# (2) Configure cloud account AWS Provider
provider "aws" {
  alias                    = "cloud"
  profile                  = "evals"
  region                   = var.aws-region
  shared_credentials_files = var.aws-shared-credentials
  assume_role {
    role_arn     = "arn:aws:iam::${var.cloud-account-management-id}:role/CrossAccountAccess"
    session_name = "terraform-${var.vendor}-cloud-mgmt"
  }
}

data "aws_caller_identity" "cloud" { provider = aws.cloud }


# Existing AWS accounts are imported into the orgs module account objects.
# See deploy.auto.tfvars to set these values.
# If not set, imports are not executed and new accounts will be created.
import {
  for_each = var.cloud-account-detections-id != "" ? {
    adopt = var.cloud-account-detections-id
  } : {}
  # Import existing detections account
  to = aws_organizations_account.detections
  id = var.cloud-account-detections-id
}

import {
  for_each = var.cloud-account-protections-id != "" ? {
    adopt = var.cloud-account-protections-id
  } : {}
  # Import existing protections account
  to = aws_organizations_account.protections
  id = var.cloud-account-protections-id
}
