 /* Author: mahesh.singh@multitvsolution.com
 * Dated :  2019-20
 */


#include <iostream>
#include <fstream>
#include <limits>
#include "FPAnalaysis.h"




int main(int argc, char *argv[]) {

    FPAnalaysis *fpobj; 
   try {	
       // create class objeect
       fpobj = new FPAnalaysis(argc, argv);


   } 
   catch (const std::exception& e) {
    std::cout << "returining error 1 \n";
     return 0;

   }
   
   int status = 0;
   // look this has to go until ether there is no key left in map file, or 
   // total no. of keys in map file.
   int map_size = fpobj->getDataBaseMapSize();

  // while ( true)  {
	   int index = 0;
	   while (index < map_size) {

		   //cout <<"processing iteration for remaining keys " << index <<endl;
		   fpobj->reset_buffer(); // reset the segment. 
		   //status = fpobj->computeSegment();
		   status =fpobj->computeCompleteSegment();
		   if (status < 0) {
			   break;
		   }
		   //fpobj->readonceshot(4);

		   //cout <<"processing complete " <<endl; 
		   ++index;
	   }

	   fpobj->show_frequency();
	   fpobj->show_startUptime();


   //}
   cout <<"succesfully checked " <<endl;
   return 0;   

}


