locals {
  name_query = {
    esxi-vcenter : "ESXi-vCenter-v8"
    freebsd-opnsense : "OPNsense 26.1.5-15b139b4-a82f-4a8f-a48b-00888fcb1c88"
    linux-kali : "debian-kali-*2026*"
    linux-ubuntu-noble : "ubuntu/images/hvm-ssd-gp3/ubuntu-noble-24.04-amd64-server-*"
    windows-desktop-11 : "Windows11"
    windows-server-2022 : "Windows_Server-2022-English-Full-Base*"
    windows-server-2025 : "Windows_Server-2025-English-Full-Base*"
    macos-intel-ventura : "amzn-ec2-macos-13*" # [static] macOS x86_64 Ventura 13.6.4 AMI
    macos-arm-ventura : "amzn-ec2-macos-13*"   # [static] macOS arm64 Ventura 13.6.4 AMI
    macos-arm-monterrey : "amzn-ec2-macos-12*" # [latest] macOS Monterey 12 AMI
    macos-arm-sonoma : "amzn-ec2-macos-14*"    # [static] macOS arm64 Sonoma 14.3 AMI
  }

  owners = {
    esxi-vcenter : "self"
    freebsd-opnsense : "679593333241"   # freebsd
    linux-kali : "679593333241"         # Kali Organization (https://www.kali.org/docs/cloud/aws/)
    linux-ubuntu-noble : "099720109477" # Canonical
    windows-desktop-11 : "self"
    windows-server-2022 : "amazon"
    windows-server-2025 : "amazon"
    macos-intel-ventura : "amazon"
    macos-arm-ventura : "amazon"
    macos-arm-monterrey : "amazon"
    macos-arm-sonoma : "amazon"
  }
}
