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

variable "category" {
  type        = string
  description = "Category of resource group (used for ansible automation)"
}

variable "cloud-identity-store-id" {
  type        = string
  description = "AWS IAM Identity Center Store ID of the pattern 'd-[0-9a-f]{10}'"
}

variable "cloud-account-management-id" {
  type        = string
  description = "12-digit AWS Account ID for the cloud management (parent) account"
}

variable "cloud-account-detections-id" {
  type        = string
  description = "Reuse existing account to associate with Detections on AWS"
  default     = ""
}

variable "cloud-account-protections-id" {
  type        = string
  description = "Reuse existing account to associate with Protections on AWS"
  default     = ""
}

variable "vendor" {
  type        = string
  description = "Name of vendor to associate to range"
}

variable "tags" {
  type        = map(string)
  description = "A map of tags to add to all resources"
  default     = {}
}

variable "account-detections-email" {
  type        = string
  description = "Email address to associate with the Detections AWS account"
}

variable "account-protections-email" {
  type        = string
  description = "Email address to associate with the Protections AWS account"
}
