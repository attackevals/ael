category                     = "er8"
aws-region                   = "us-east-1"
aws-bucket-name              = "er8-vendor-resources"
aws-shared-credentials       = ["~/.aws/credentials"]
cloud-account-management-id  = "" # aws.cloud
cloud-identity-store-id      = "" # aws.cloud
cloud-account-detections-id  = "" # aws.cloud-detections (import existing)
cloud-account-protections-id = "" # aws.cloud-protections (import existing)
account-detections-email     = ""
account-protections-email    = ""
vendor                       = "enterpriseround8"
tags = {
  Vendor      = "enterpriseround8"
  Category    = "er8"
  Name        = "er8-enterpriseround8"
  Performer   = "er8-enterpriseround8"
  Provisioner = "terraform"
}
