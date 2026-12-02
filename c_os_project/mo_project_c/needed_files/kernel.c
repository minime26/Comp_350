/* Name: Mohammed Miahjee */

/*  Changes               */
/*  Date    Edits               */
/*  ====    ==================               */
/*  10/13   Added carriage return to readString method to avoid printing directly below. */



/*prototypes*/
printString(char*);               /*interrupt 0x10  */
readString(char*);            /*interrupt 0x16  */
readSector(char*, int);
printChar(char);
void handleInterrupt21(int, int, int, int);
void readFile(char* file, char* buffer, int* address);
void executeProgram(char*); 
void terminate();       //infinite loop to hang up the computer

main() {

//      char a[80];
//	char* msg = "Hello World";
//	char buffer[512];
//	char* msg3 = "\r\n\nHello World!\r\nThis message was called from the int-21 call.\r\n\n";
	
//	int l = 11;			/*length of string*/
	
//	int start = 0xB800;		/*starting memory add*/
//	int offset = 0x140;		/*offset to third line*/
//	int color = 0x7;		/*color - white*/
	
//	int i;
	
//	for (i=0; i<l;i++) {
	
//		putInMemory(start, offset, msg[i]);	/*Load next char to memory*/
//		putInMemory(start, offset+1, color);	/*Load color to memory*/		

//		offset += 2;				/*2 bytes/ character*/

//	}
	

	
//	readSector(buffer, 30);          /*Read from sector 30 and save to buffer  */
  //      printString(buffer);            /*Print buffer  */
        
        
        
        //0-printString, 1-readString, 2-readSector 4-executeProgram 5-terminate
//        interrupt(0x21,0,msg3,0,0);     /*Print msg3    */  
//        interrupt(0x21,0,"\r\nEnter a line: ",0,0);     
//        interrupt(0x21,1,a,0,0);     /*Read input - echo */
//        interrupt(0x21,0,"\r\nYou entered: ",0,0);  
//        interrupt(0x21,0,a,0,0);     /*print input from last Int_21 call*/
        
//        interrupt(0x21,0,"\r\n",0,0);
          
          //test project c step 1
//          char buffer[13312];  /*max size of a file  */
//          int sectorsRead;
//          makeInterrupt21();              /*Ties custom function to Int 21 call.  */
//          interrupt(0x21, 3, "messag", buffer, &sectorsRead);  /*read the file into buffer*/
//          if (sectorsRead > 0)
//            interrupt(0x21, 0, buffer, 0, 0); /*print out the file*/
//          else
//            interrupt(0x21, 0, "messag not found \r\n", 0, 0); /*no sectors read? print an error*/

        //Call executeProgram - read tstpr2 to buffer, place in 0x2000, start the program
       
       makeInterrupt21();              /*Ties custom function to Int 21 call.  */
       interrupt(0x21, 4, "shell", 0, 0);    //calls int-21 to execute shell 
        
          

	while(1);					/*Infinite loop*/

}


/*--------------------------------------*/

/* Print char to screen */
printChar(char c) {
  interrupt(0x10, 0xe*256+c,0,0,0);   //Print c to screen

}

/*Print to screen */
printString(char* chars)          
{
  int i = 0;                    /*index*/
  
  while(chars[i] != 0x0)        //Stop at 0x0
  {
    char al = chars[i];                         //al = char at i
    interrupt(0x10, 0xe*256+al, 0, 0, 0);       //interrupt 0x10
    
    i += 1;
  }
}

/*--------------------------------------*/
/*Read from input and print to screen */
readString(char* msg)
{
  int i = 0;
  char a;
  while(1)                        /*Loop indefinitely */
  {
    a = interrupt(0x16, 0, 0, 0, 0);   /*call interrupt 0x16 */
    if (a == 0xd)                           /*Stop when 0xd (enter) is pressed  */
    {
      msg[i] = 0xa;                         /*Add \n + \r + 0x0 at the end */
      msg[i+1] = '\r';  
      msg[i+2] = 0x0;
      
      interrupt(0x10, 0xe*256+msg[i], 0, 0, 0);   /*print line feed */  
      interrupt(0x10, 0xe*256+msg[i+1], 0, 0, 0);   /*print carriage return */
 
      break;
    }
    else if (a == 0x8)    /* if backspace is pressed  */
    {
        if (i >0) {
        i -= 1;           /* decrease the index to override last entered char */
        interrupt(0x10, 0xe*256+'\b',0,0,0);    /* move back, clear and move back to reset  */
        interrupt(0x10, 0xe*256+' ',0,0,0);
        interrupt(0x10, 0xe*256+'\b',0,0,0);
        }
        continue;         /* skip the rest of the cycle */
    
    }
    
    msg[i] = a;        /*add the entry to the array and increment */
    interrupt(0x10, 0xe*256+a, 0, 0, 0);      //print as the user types
    i += 1;
  }
  
}

/*Read from a specific sector and save to a char array- interrupt 0x13  */
readSector(char* buffer, int sector)
{

  int ah = 2;      /*BIOS to read from a sector  */
  int al = 1;       /*# of sectors to read  */
  int bx = buffer;   /*Store read daprintChar(char c)ta to  */
  int ch = 0;       /*track */
  int cl = sector+1;  /*Relative sector (sector+1)  */
  int dh = 0;       /*head  */
  int dl = 0x80;     /*device number - 0x80 = hard disk  */
  
  int ax = ah*256+al; int cx = ch*256+cl; int dx = dh*256+dl;
  

  /* Int 0x13 - read from sector 30 -> buffer (bx)  */
  interrupt(0x13, ax, buffer, cx, dx);        

}

/*Custom function to tie to interrupt 0x21  */
void handleInterrupt21(int ax, int bx, int cx, int dx)
{
  switch (ax) {   /*0-printString, 1-readString, 2-readSector */
    case 0:
      printString(bx);   /*bx = address of char array to print  */
      break;
    
    case 1:
      readString(bx);     /*bx = Char array to save user input  */
      break;
  
    case 2:
      readSector(bx,cx);  /*bx = save to, sector to read from */
      break;
      
    case 3:
        /*bx=filename, cx=buffer, dx=int* for # of sectors read  */
      readFile(bx, cx, dx); 
      break;
      
    case 4:
      executeProgram(bx);
      break;
      
    case 5:   //hang up using infinite loop
      terminate();
      break;
    
    default:
      printString("\r\nInvalid option selected.");
      break;
  }
}
  /*Function to read a file into a buffer */
void readFile(char* fname, char* buffer, int* read) {

  int entries = 16;   /*# of entries  */
  int len = 6;        /*length of filename  */
  int sectors = 26;   /*max # of sectors  */
  char entry[512];  /*to load sector  */
  int found = 1;
  int b = 32;           /*length of each entry in directory  */
  int bufferAd = 0;     /*current address of buffer */
  
  int i;
  int j;
  int x;              /*Holds the index of the current entry*/
  *read = 0;          /*# of sectors read */
  
  interrupt(0x21, 2, entry, 2, 0);   /*Read from directory(sector 2) > entry*/
  for(i=0; i < 16; i++) {
    x = i*b;                    /*start point for the current cycle*/
    found = 1;
    for (j=0; j < len; j++) {
        /*check if filename matches*/
        if (entry[x+j] != fname[j]) {
          found = 0;
          break;                  /*break if not */
        }
    }
    if (found == 1) break;      /* if filename found, continue*/
    if(i == 15) {
      *read = 0;         /*Otherwise, return if its the last iteration */
      return;
    }
  }
  for (j = 0; j < sectors; j++) {   /*Search for sector numbers */
      i = x+6+j;                    /*bookmark the point after filename */
      /*Check for 0 entry   */
      if(entry[i]==0) return;
      bufferAd = 512 * *read; /*address = 512 * number of sectors read*/
      //read sector at entry[i] onto the buffer
      interrupt(0x21, 2, buffer+bufferAd, entry[i],0);  
      *read += 1;            /*Increment the number of sector read */
  }
}
 
//Load a program to an array, transfer to a segment and jump to the program
void executeProgram(char* name) {
  char buffer[13312];   //buffer to hold the a file
  int start = 0x2000;
  
  int readSectors;
  int limit;    //bytes 
  int i;    //counter
  
  interrupt(0x21, 3, name, buffer, &readSectors); //Call readFile to load file to buffer
  limit = readSectors * 512;     //sectors read * length of a sector
  
  for (i=0; i<limit; i++)     // i -> limit
    putInMemory(start, i, buffer[i]);   //buffer[i] -> 0x2000 + i  
  
  launchProgram(start);   //Asm function - sets up registers and jump to program.

}

//Invite loop to hang up
void terminate() { 
  char shellName[6];    //Char array to hold name of shell 
  shellName[0] = 's';
  shellName[1] = 'h';
  shellName[2] = 'e';
  shellName[3] = 'l';
  shellName[4] = 'l';
  shellName[5] = '\0';
  
  executeProgram(shellName);    //launch shell
}







