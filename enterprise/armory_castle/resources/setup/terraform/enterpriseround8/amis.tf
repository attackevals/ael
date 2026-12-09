module "amis" {
  source                 = "../modules/aws/amis"
  pin_windows_desktop_11 = "ami-0c865ff884c0cecab" # self
  # pin_windows_server_2025 = "ami-01a15dfc48279bf55" # marketplace
  pin_linux_ubuntu_noble = "ami-009d9173b44d0482b" # marketplace
  pin_esxi_vcenter       = "ami-02f3925947742c3da" # self
  pin_linux_kali         = "ami-09e99f75cc7592017" # marketplace
}

## Check AMIs
# aws ec2 describe-images \
#   --image-ids <ami_id> \
#   --query 'Images[0].{Name:Name,OwnerId:OwnerId,OwnerAlias:ImageOwnerAlias,CreationDate:CreationDate}' \
#   --output table

# ami_ids
locals {
  __base_os = {
    allo : module.amis.windows-server-2025
    ammonite : module.amis.linux-ubuntu-noble
    ankylo : module.amis.windows-desktop-11
    arctodus : module.amis.linux-ubuntu-noble
    brachio : module.amis.esxi-vcenter
    bronto : module.amis.esxi-vcenter
    cavebear : module.amis.freebsd-opnsense
    cerato : module.amis.windows-desktop-11
    dilopho : module.amis.windows-desktop-11
    diplo : module.amis.linux-ubuntu-noble
    dimetrodon : module.amis.windows-desktop-11
    direwolf : module.amis.freebsd-opnsense
    dunkle : module.amis.linux-ubuntu-noble
    giantsloth : module.amis.linux-ubuntu-noble
    gigano : module.amis.linux-ubuntu-noble
    hippodraco : module.amis.linux-ubuntu-noble
    iguanadon : module.amis.linux-ubuntu-noble
    jumpbox : module.amis.windows-server-2025
    jumpbox2 : module.amis.windows-server-2025
    mammoth : module.amis.windows-server-2025
    mastodon : module.amis.windows-server-2025
    megalo : module.amis.windows-desktop-11
    microraptor : module.amis.linux-ubuntu-noble
    milliraptor : module.amis.linux-ubuntu-noble
    nanoraptor : module.amis.linux-ubuntu-noble
    opabinia : module.amis.linux-ubuntu-noble
    utahraptor : module.amis.linux-ubuntu-noble
    picoraptor : module.amis.linux-ubuntu-noble
    preflights : module.amis.linux-kali
    pterodactyl : module.amis.windows-desktop-11
    sabertooth : module.amis.linux-ubuntu-noble
    spino : module.amis.windows-desktop-11
    stego : module.amis.windows-server-2025
    trex : module.amis.linux-kali
    triceratops : module.amis.windows-server-2025
    trilobyte : module.amis.linux-ubuntu-noble
    velociraptor : module.amis.windows-server-2025
  }

  ## change to desired AmiVersion
  amis = local.__base_os
}
