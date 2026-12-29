#include  <stdio.h>
#include  <stdlib.h>
#include  <windows.h>

#define MAX_DATA 1020

typedef struct Data Data  ;
struct Data  {
    char *message ;
    int data_id ;
    size_t pos ;
    char data_input [MAX_DATA] ;
    char *filename;

};
typedef struct Node Node  ;
struct Node  {
 
    int node_id ;
    Data data  ;

    Node *next  ;
};

FILE *file1=NULL ,*file2=NULL;
static HANDLE g_globHandle1 , g_globHandle2;
static CRITICAL_SECTION cs1 , cs2;
static int status  = -1 ;
int  openFile (const char *filename) {

      file1 = fopen (filename ,  "r") ;
      if(!file1) {
        perror("error open file  ") ;
        return  status ;
      }
      fclose(file1);
      return status;
}