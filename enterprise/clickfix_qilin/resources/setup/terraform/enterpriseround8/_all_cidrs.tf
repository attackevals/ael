locals {
  detections-cidr     = "10.22.0.0/16"
  detections-nat-cidr = "10.16.0.0/17"
  detections-tgw-cidr = "10.19.0.0/24"
  detections-vpn-cidr = "10.45.0.0/24"

  protections-cidr     = "10.23.0.0/16"
  protections-nat-cidr = "10.7.0.0/17"
  protections-tgw-cidr = "10.29.0.0/24"

  neutral-vpc-cidr     = "75.2.0.0/16"
  neutral-support-cidr = "11.11.0.0/16"
  neutral-tgw-cidr     = "122.8.199.0/24"
  openvpn-cidr         = "172.16.0.0/16"
  egress-cidr          = "0.0.0.0/0"

  cloud-cidr-detections  = "10.92.0.0/16"
  cloud-cidr-protections = "10.33.0.0/16"
}
