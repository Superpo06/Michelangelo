building with WSL, docker, grub, and qemu

docker gives the crosscompilation GCC 
grub serves for the multiboot loader
qemu does the emulating of the disk

to run 
```docker build buildenv -t le-log-machine```  
```docker run --rm -it -v ${PWD}:/root/env le-log-machine```  
```make build-x86_64```  
```exit```  
```qemu-system-x86_64 -cdrom dist/x86_64/kernel.iso```  
