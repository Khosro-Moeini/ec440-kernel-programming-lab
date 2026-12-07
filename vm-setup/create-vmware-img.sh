#!/usr/bin/env bash
set -euo pipefail

IMG_DIR="/tmp"

PASSWORD="ubuntu"
OVA="ubuntu-26.04-server-cloudimg-amd64.ova"
URL="https://cloud-images.ubuntu.com/releases/resolute/release"

rm -f "${IMG_DIR}/${OVA}"
wget -P "${IMG_DIR}" "${URL}/${OVA}"
rm -f "${IMG_DIR}/cloudimg.vmdk"
tar -xOf "${IMG_DIR}/${OVA}" --wildcards '*.vmdk' > "${IMG_DIR}/cloudimg.vmdk"
rm "${IMG_DIR}/${OVA}"
rm -f "${IMG_DIR}/disk.vmdk"
vmware-vdiskmanager -r "${IMG_DIR}/cloudimg.vmdk" -t 0 "${IMG_DIR}/disk.vmdk"
rm "${IMG_DIR}/cloudimg.vmdk"

cat > user-data <<EOF
#cloud-config
password: "$PASSWORD"
chpasswd: { expire: false }
EOF

cat > meta-data <<EOF
instance-id: vm-1
EOF

genisoimage -quiet -output "${IMG_DIR}/seed.iso" -volid cidata -joliet -rock user-data meta-data
