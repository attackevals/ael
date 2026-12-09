terraform {
  backend "s3" {
    bucket = "er8-vendor-resources"
    region = "us-east-1"
    key    = "enterpriseround8/orgs.tfstate"
  }
}
