

main() {
  
  char* shellPrompt = "SHELL> ";    //Shell prompt
  char* err = "Bad Command!\r\n\n";   //error message - bad command
  char buffer[13312];               //a buffer to hold string
  int match = 1;
  char* cmd = "exec ";
  char filename[512]; 
  int i;  //index
  int j=0;
  
  syscall(0, shellPrompt);    //display prompt
  syscall(1, buffer);         //save user input in buffer
  
  for (i=0 ; i < 5 ; i++)   //length of command
  {
    if (buffer[i] != cmd[i])
    {
      syscall(0, err);        //display error and repeat
      match = 0;      
      break;
    }

  }
  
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

  syscall(5);   //call terminate

}
