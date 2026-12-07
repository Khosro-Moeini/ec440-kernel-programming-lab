# VM setup 

## VMware Workstation on Linux

### Image Creation 

Run `create-vmware-img.sh` to create a ready-to-boot VMware Workstation image for the lab.
The script creates `/tmp/disk.vmdk` and `/tmp/seed.iso`.
Copy `/tmp/disk.vmdk` to `/tmp/<terrier###>.vmdk`. For example for terrier001:
```bash
cp /tmp/disk.vmdk /tmp/terrier001.vmdk
```

### VM Creation

Follow these steps to create the VM using the GUI.
* Open VMware Workstation
* Select "Create a New Virtual Machine"
* Select "Custom (advanced) mode and "Next"
* "Next"
* Select "I will install the operating system later" and "Next"
* Select "Linux" and "Ubuntu" and "Next"
* "Next"
* "Next"
* "Next"
* "Next"
* "Next"
* "Next"
* Select "Use an existing virtual disk" and "Next"
* Put `/tmp/terrier###.vmdk` as disk and "Next"
* Select "Keep Existing Format"
* "Finish"
* "Close"
* Select "CD/DVD (SATA)"
* Select "Use ISO image", put `/tmp/seed.iso` as the image, and "Save"
* Done

Boot your VM and login with `ubuntu` as username and password.
Run the following commands once logged in.
```bash
sudo apt update
sudo apt install build-essential bpftrace
```
