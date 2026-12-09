data "aws_ami" "main" {
  filter {
    name   = "image-id"
    values = [var.ami_id]
  }
}

locals {
  # Device names already defined in the AMI's block device mappings.
  # When using a custom multi-drive AMI, these will include /dev/xvdf etc.
  # and the instance will inherit those volumes from the snapshot automatically.
  ami_device_names = toset([for bdm in data.aws_ami.main.block_device_mappings : bdm.device_name])

  # device names for extra volumes
  available_devices = ["xvdf", "xvdg", "xvdh", "xvdi", "xvdj", "xvdk"]
  allocated_devices = [for d in local.available_devices : d if !contains(local.ami_device_names, d)]

  # Only attach extra volumes for device names NOT already in the AMI.
  # On a fresh OS AMI: produces N new volumes.
  # On a custom multi-drive AMI: produces 0 (AMI snapshots populate them).
  extra_devices = slice(local.allocated_devices, 0, min(var.count_volumes, length(local.allocated_devices)))
}

resource "aws_iam_instance_profile" "main" {
  name_prefix = "${var.name}-"
  role        = var.iam_role
  tags        = var.tags
}

# primary network interface
resource "aws_network_interface" "main" {
  subnet_id               = var.subnet_id
  security_groups         = var.security_group_ids
  private_ip_list         = concat([var.private_ip], var.private_ips)
  private_ip_list_enabled = true
  source_dest_check       = false
  lifecycle {
    create_before_destroy = true
  }
  tags = merge(var.tags, {
    Name = "${var.name}-eni"
  })
}

# create vm
resource "aws_instance" "main" {
  ami                         = var.ami_id
  instance_type               = var.instance_type
  key_name                    = var.key_name
  get_password_data           = var.get_password_data
  user_data                   = local.win_user_data
  user_data_replace_on_change = false

  iam_instance_profile = aws_iam_instance_profile.main.name

  network_interface {
    device_index         = 0
    network_interface_id = aws_network_interface.main.id
  }

  root_block_device {
    volume_size           = var.disk_size
    volume_type           = var.disk_type
    delete_on_termination = true

    tags = merge(var.tags, {
      Name        = "${var.name}-vol"
      Description = var.description
      Hostname    = var.hostname
    })
  }

  # Extra data volumes — only created for device names NOT already in the AMI.
  # If the AMI is a custom multi-drive snapshot, this loop produces zero blocks
  # and the instance picks up volumes directly from the AMI's snapshots.
  dynamic "ebs_block_device" {
    for_each = local.extra_devices
    content {
      device_name           = ebs_block_device.value
      volume_size           = var.disk_size_volumes
      volume_type           = var.disk_type
      delete_on_termination = true

      tags = merge(var.tags, {
        Name       = "${var.name}-vol${ebs_block_device.key + 1}"
        sourceHost = var.name
        Hostname   = var.hostname
      })
    }
  }

  lifecycle {
    ignore_changes = [
      user_data,
      tags,
      tags_all,
      root_block_device,
      ebs_block_device, # critical: prevents drift when AMI changes
    ]
  }

  tags = merge(var.tags, {
    Name             = var.name
    Hostname         = var.hostname
    Description      = var.description
    SnapshotRequired = var.snapshot_required
    Scope            = var.scope
  })

  depends_on = [
    aws_iam_instance_profile.main,
    aws_network_interface.main,
  ]
}
