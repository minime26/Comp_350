#!/bin/bash

#Name: Mohammed Miahjee
 
#---Creates machine code file labeled "bootload"
nasm bootload.asm		

#---input_file=/dev/zero | output_file=diskc.img | block_size/sector=512 bytes
#---copy 512-byte of zeros 1000 times to diskc.img
dd if=/dev/zero of=diskc.img bs=512 count=1000		

#---Copy bootload into the 1st sector of diskc.img 
dd if=bootload of=diskc.img bs=512 count=1 conv=notrunc

#---Copy message.txt to diskc.img at sector 30 - > replaced with loadFile
#dd if=message.txt of=diskc.img bs=512 count=1 seek=30 conv=notrunc

#---Compile kernal.c -> kernel_c.o
bcc -ansi -c -o kernel_c.o kernel.c

#---Compile kernel.asm -> kernel_asm.o
as86 kernel.asm -o kernel_asm.o

#---Link kernel_c.o & kernel_asm.o -> kernel
ld86 -o kernel -d kernel_c.o kernel_asm.o

#Complile loadFile - reads a file and writes to diskc.img, modifying Map and Directory
gcc -o loadFile loadFile.c	

#Copy kernel to diskc.img, block_size=512 bytes, at sector 3
#dd if=kernel of=diskc.img bs=512 conv=notrunc seek=3
#----------------Replace the above with the loadFile to save kernel to disk
./loadFile kernel

#--compile shell and link to userlib
bcc -ansi -c -o shell_c.o shell.c
as86 userlib.asm -o userlib_asm.o
ld86 -o shell -d shell_c.o userlib_asm.o
./loadFile shell

#./loadFile message.txt	#save message.txt to disk and update map/directory

#Compile and load tstpr1
#bcc -ansi -c -o tstpr1.o tstpr1.c
#as86 -o userlib.o userlib.asm
#ld86 -d -o tstpr1 tstpr1.o userlib.o
#./loadFile tstpr1


#Compile and load tstpr2
bcc -ansi -c -o tstpr2.o tstpr2.c
as86 -o userlib.o userlib.asm
ld86 -d -o tstpr2 tstpr2.o userlib.o
./loadFile tstpr2



#---Launch simulator
java -jar ../emumaker86/simulator.jar
