building with WSL, docker, grub, and qemu

docker gives the crosscompilation GCC 
grub serves for the multiboot loader
qemu does the emulating of the disk

to compile from a docker container
```docker build buildenv -t le-log-machine``` 
```docker run --rm -it -v ${PWD}:/root/env le-log-machine``` 
```make build-x86_64``` 
```exit``` 

to compile on linux env
```make build HOST_BUILD=1```

to run
```qemu-system-x86_64 -cdrom dist/x86_64/kernel.iso``` 

requirement for fedora
```sudo dnf install gcc binutils nasm grub2-tools grub2-tools-extra xorriso qemu-system-x86```
