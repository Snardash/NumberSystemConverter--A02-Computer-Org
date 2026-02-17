#include <stdio.h>//standard input/output library

int main (){ //main function statement
        
    for(int i=0; i<3;i++){
    printf("Print a thing");
    printf("whatevber stuff\n");
    }
    printf(" This is anotehr statement outside of the loop. \n");
    char red[]= "thign is red";
    int redNumber=32;
    printf("%s is the %i of that/n",red,redNumber, "\n");
    //a pointer is just a memory address 
    int num =10;
    printf("%p \n", &num); //prints memory address

    //storing a pointer in a variable. Varaible is an int 

    //  P O I N T E R S
    int *pNum= &num;
    printf("%p \n", pNum);
    printf("%d \n", *pNum);

    // Basic Artihmetic

    printf("%d \n",2*3);
    printf("%d \n",10%3);
    printf("%d\n",1+2*3);
    printf("%d\n",10/3);


//U S E R   I N P U T

char name[10];
printf("Enter your name: ");
fgets(name,10, stdin); /* 
name is varaible, 10 is a buffer so the user can't enter
any amount of characters they want
and stdin is what allows the cursor thingy to cursor  
*/
printf("Hello %s \n",name);

int age;
printf("Enter your age");
scanf("%d", &age);
printf("You are %d\n", age);

char grade;
printf("Enter your grade: ");
scanf("")
    
    
    
    
    return 0;//can be omitted in later C versions 
}
