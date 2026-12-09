# TODO: unused
locals {
  # Run the kali setup script for the VM.
  user_data = can(file("../setup.sh"))
}
