#!/bin/sh
# pack.sh <version>: the release's ZIP, out/BioShock-2-Remastered-Reborn-<version>.zip
set -e
cd "$(dirname "$0")"; V=${1:?version}; O=out/pack; rm -rf $O; mkdir -p $O/BioShock2Reborn/dxvk $O/BioShock2Reborn/licenses
cp out/d3d11.dll $O/; cp deps/dxvk-3.2.1/x32/d3d11.dll deps/dxvk-3.2.1/x32/dxgi.dll $O/BioShock2Reborn/dxvk/
mkdir -p $O/BioShock2Reborn/textures; T=pkg/textures; [ -d $T ] || T=../BioShock2Reborn/textures; cp $T/*.pst $T/*.fix $O/BioShock2Reborn/textures/
cp pkg/licenses/* $O/BioShock2Reborn/licenses/; cp pkg/gamecontrollerdb.txt $O/BioShock2Reborn/; sed "s/@VERSION@/$V/" pkg/README.txt | sed 's/$/\r/' > $O/BioShock2Reborn/README.txt
rm -f "out/BioShock-2-Remastered-Reborn-$V.zip"; (cd $O && zip -qr9 "../BioShock-2-Remastered-Reborn-$V.zip" .); unzip -l "out/BioShock-2-Remastered-Reborn-$V.zip"
