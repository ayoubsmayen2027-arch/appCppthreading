#include "Include.h"


#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include  <ctime>
#include <cstdio>
//#include <chrono>
static CRITICAL_SECTION cv_main ;
void logger (const std::string & filename ,  const  std::string &data) {

    std::ofstream  off(filename.c_str(), std::ios::app) ;
    off <<  data   ; 
    off << "\n" ; 
    off.close();
}
void loop (int m ,time_t start , time_t end)  {
    int  i = 0 ; 
    std::string data  ;
    while (m <  difftime(end,start)*2) {
        EnterCriticalSection(&cv_main);
        Sleep(800);
      
        m+= i ;

        std ::cout  <<"i = " <<   i  <<  std::endl;
        
        i++ ;
        LeaveCriticalSection(&cv_main);
    }
}
int main(int argc , const char *argv[])
{

   
 
    InitializeCriticalSection(&cv_main);
    time_t start  , end;
    const char *TAG  = "%s_app_version";
    char stag [1024] = {"\0"} ;
    
    if(argc > 1 ) 
    sprintf(stag, TAG,argv[1]);
    else sprintf(stag,TAG,"ayoubob");

    time(&start);
    std::cout <<  stag <<  std::endl;
    std::ifstream  file ("Include.h") ;
    Sleep(1000);
    std::stringstream line  ; 
    line <<   file.rdbuf();


    int i = 0 ;
    std::cout  <<  line .str()<<  std::endl;
    logger("logger.txt", line.str());
    time(&end);
    loop(i,start,end);
    std::cout <<  difftime (end,start) << std::endl;
    std::string data ="" ; 
    char  message  [1024] ; 
    sprintf(message,"time is %f",difftime(end,start));
    data  = std::string(message );
    logger("logger.txt" ,data );
    file.close();
    DeleteCriticalSection(&cv_main);
    return  1 ;

}