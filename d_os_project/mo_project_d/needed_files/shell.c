
//prototypes
int validCommand(char*, int);   //check if command is valid
int exec(char* buffer);     //  exec [filename]
int dir(char* buffer);      //  ~ ls
void print(char* msg);      //print
void num(int size, char* new); //load new with with a string rep of size
int mod(int a, int b);    //% operator 
int del(char* buffer);    //  del [filename]
int matchFilename(char* dir, int index, char* filename); //helper method to find/match filename
int copy(char* buffer); //  copy [filename] [filename2]
int create(char* buffer); // create [filename]

main() {
  
  char* shellPrompt = "SHELL> ";    //Shell prompt
  char* err = "Bad Command!\r\n\n";   //error message - bad command
  char buffer[13312];               //a buffer to hold string
  int match = 0;
  

  
  syscall(0, shellPrompt);    //display prompt
  syscall(1, buffer);         //save user input in buffer
  
//  match = exec(buffer);     //check for exec command, execute file if so
  if (exec(buffer) == 1)
    match = 1;
  else if (type(buffer) == 1)
    match = 1;
  else if (copy(buffer) == 1)
    match = 1;
  else if (create(buffer) == 1)
    match = 1;
  else if (dir(buffer) == 1)
    match = 1;
  else if (del(buffer) == 1)
    match = 1;
    
  if (match == 0)
    print(err);
  
  
  

  syscall(5);   //call terminate

}
//=====END OF MAIN===================

void print(char* msg) 
{
  syscall(0, msg);        //display msg
  
}

//check if command is valid
int validCommand(char* cmd, int length, char* buffer) {
  int match = 1;
  int i;
  for (i=0 ; i < length ; i++)   //length of command
  {
    if (buffer[i] != cmd[i])
    {
      
      match = 0;      
      break;
    }
    
  }
  return match;
}
//==============

int create(char* buffer) {
  char filename[512]; 
  char line[13312];
  char file[13312];  /*max size of a file  */
  int sectors;    //to hold # of sectors
  int i = 7;  //index of start of filename
  int j=0;
  
  char* type = "create "; //command
  int length = 7;       //length of command
  int match;
  
  match = validCommand(type, length, buffer);   //check if command matches 
  
  if (match == 0) return match; //return if invalid command
  
  while (buffer[i] != '\0') {
    filename[j++] = buffer[i++];   //get filename from buffer > filename
  }
  
  //strip the "\n\r" from readstring call on buffer in main
  filename[j-2] = 0x0; 
  j=0; i=0;
  syscall(0, "\r\nEnter file contents line by line, pressing Enter after each line. Enter a blank line to finish:\n\n\r");
  syscall(1, line);
  
  while (line[0] != '\0' && line[0] !=  '\n') {   //check for enter or null on input
    while(line[j] != '\0') {        //save input in file
      file[i++] = line[j++];
    }
    j=0;    //reset j counter
    syscall(1, line);   //get another line from user and repeat until empty line
  }
  file[i-2] = '\0';   //strip "\r\n" from readString call
  //get # of sectors
  sectors = i/512;    
  if (mod(i,512) > 0) sectors += 1;
  
  //write file to disk
  syscall(8, file, filename, sectors);    
  
  return match;
}
//==============
//copy command - return 1 on success
int copy(char* buffer) {
  char filename[512];
  char filename2[512];
  char origFile[13312];
  int sectors;
  int i = 5;  //index of start of filename
  int j=0;
  
  char* copy = "copy "; //command
  int length = 5;       //length of command
  int match;
  
  match = validCommand(copy, length, buffer);   //check if command matches 
  
  if (match == 0) return match; //return if invalid command
  
  while (buffer[i] != ' ') {
    filename[j++] = buffer[i++];    //get filename
  }
  filename[j] = '\0';
  i++;  //inc i - past the second space to read second filename
  j = 0;   //reset counter
  while (buffer[i] != '\0') { 
    filename2[j++] = buffer[i++];    //get second filename
  }
  //strip the "\n\r" from readstring call on buffer in main
  filename2[j-2] = 0x0; 
  
  syscall(3, filename, origFile, &sectors);   //read file "filename" > origFile
  
  if (sectors > 0) {
    syscall(8, origFile, filename2, sectors); //writeFile
  }
  else
    syscall(0, "\r\nFile not found.\r\n");
  
  
  return match;

}
//==============
//type command - return 1 on success
int type(char* buffer) {
  char filename[512]; 
  char file[13312];  /*max size of a file  */
  int sectors;    //to hold # of sectors
  int i = 5;  //index of start of filename
  int j=0;
  
  char* type = "type "; //command
  int length = 5;       //length of command
  int match;
  
  match = validCommand(type, length, buffer);   //check if command matches 
  
  if (match == 0) return match; //return if invalid command
  
  while (buffer[i] != '\0') {
    filename[j++] = buffer[i++];   //get filename from buffer > filename
  }
  
  //strip the "\n\r" from readstring call on buffer in main
  filename[j-2] = 0x0;    
  
  syscall(3, filename, file, &sectors);   //read file "filename" > file
  
  if (sectors > 0) {
    syscall(0, file);
    syscall(0, "\r\n\n");
  }
  else
    syscall(0, "\r\nFile not found.\r\n");
  
  return match;

}
//==============

//return 1 if successful, 0 otherwise
int exec(char* buffer) {
  char filename[512]; 
  int i = 5;  //index of start of filename
  int j=0;
  
  char* exec = "exec "; //command
  int length = 5;       //length of command
  int match;
  
  match = validCommand(exec, length, buffer);   //check if command matches 
  //execute if match
  if (match==1) {   //if command was a match, get filename
    while (buffer[i] != 0x0) //check until end of string
    {
      filename[j] = buffer[i];  //get filename
      i += 1;   //increment i
      j += 1;   //inc j
    }    
    filename[j-2] = 0x0;    //strip the "\n\r" from readstring call
    
    syscall(4, filename);   //execute given program
  }
  return match;

}
//==============

//=====dir command===========
int dir(char* buffer) 
{
  char* dir = "dir";
  int length = 3;
  char filenames[512];    //for directory sector
  char filename[7];       //get filename
  char fileSize[512];     //load file size
  
  int totalFiles = 16;
  int file = 6;           //length of filenames
  int ad;                 //current address
  int sectors;            //# of sectors
  int i;
  int j;
  int match;
  char buff[13312];     //placeholder for saving a file to (to get # of sectors)
  char size[512];
  
  match = validCommand(dir, length, buffer);
  
  if (match == 1) 
  {
    syscall(2, filenames, 2);    //read directory and save to filenames
    if (filenames[0] == '\0') {
      syscall(0, "\r\nempty directory\r\n");
    }
    
    for (i = 0; i < totalFiles; i++)   //loop 16x - # of possible files
    {
      ad = 32*i;                      //ad = total section of a file + i
      if (filenames[ad] == '\0')    //check if no filename in current section
          continue;                   //skip to next iteration
      for (j=0; j < file; j++)         //read each filename in the sector
      { 
        filename[j] = filenames[ad+j];  //get the file name and save to filename[6]
      }//END OF FILE
      
      filename[6] = '\0';
      
      syscall(3, filename, buff, &sectors);   //sectors = #of sectors
      sectors = sectors * 512;        //sectors = size of file
      
      num(sectors, size);   //get size as string
      
      syscall(0, "\n\r");
      syscall(0, filename);             //[filename]: [size]         
      syscall(0, ": ");
      syscall(0, size);
      syscall(0, " bytes");
    }//END OF READING SECTOR
    syscall(0, "\n\n\r");
    
  }//END OF match==1
  return match;
}
//==============

//=====del command===========
//return 1 if successful, 0 overwise
int del(char* buffer) {
  char filename[512]; 
  int i = 4;  //index of start of filename
  int j=0;
  
  char* del = "del "; //command
  int length = 4;       //length of command
  int match;
  
  match = validCommand(del, length, buffer);   //check if command matches 
  //execute if match
  if (match==1) {   //if command was a match, get filename
  
    while (buffer[i] != '\0') {
      filename[j++] = buffer[i++];     //load filename 
    }
    filename[j] = '\0';   
    
    syscall(7, filename);   //call delete file 
  }
  else
    return 0;   //return 0 if command didnt match
    
  return match;
}



//----------------------------------------------------------------------------

//load new with a string rep of the number 
void num(int size, char* new) {   
    int t = 0;  
    int c = size;   //current num to operate on
    int i = 0;  // counter for new char
    int x;
    int y = 0;
    int j = 0;  //current int to convert
    
    char cur;     //place holder
    
    if (c <= 0) {     //if size is 0
        new[0] = '0';
        new[1] = '\0';
    }
    
    while (c > 0) {
        j = mod(c,10);  //1111 % 10 = 1 > 111 % 10 = 1 > 11 % 10 = 1 > 1 % 10 = 1
        new[i++] = (char) (j + '0');     //'1' > '1' > '1' > '1'
        
        c = c / 10;     //1111 / 10 = 111 > 111 / 10 = 11 > 11 / 10 = 1 > 1/10=0
        // i = i+1
    }
    
    new[i] = '\0';
    
    for (x = i-1; x >= i/2; x-- ) {
        cur = new[y];         //swap last with first
        new[y] = new[x];        
        new[x] = cur;
        y++;
    }
    
}

//helper method for the % op
int mod(int a, int b) {
    int r = 0;
    
    if (a <= 0)
        return r;
    
    if (a < b) {
        return a;
    }
    
    r = a - (a / b * b);
    
    return r;
}

int matchFilename(char* dir, int index, char* filename)
{
    int match = 1;
    int i;
    
    for (i = 0; i < 6; i++)         //size of file = 6 bytes
    {
        if (filename[i] != dir[i+index])      //check each car
        {
            match = 0;
            break;
        }
        if (filename[i] == '\0')        //if end of filename, break
            break;
    }
    
    return match;
}



