/*prototype - putInMemory*/


main() {

	char* msg = "Hello World";
	int l = 11;			/*length of string*/
	
	int start = 0xB800;		/*starting memory add*/
	int offset = 0x140;		/*offset to third line*/
	int color = 0x7;		/*color - white*/
	
	int i;
	for (i=0; i<l;i++) {
	
		putInMemory(start, offset, msg[i]);	/*Load next char to memory*/
		putInMemory(start, offset+1, color);	/*Load color to memory*/		

		offset += 2;				/*2 bytes/ character*/

	}

	while(1);					/*Infinite loop*/

}
