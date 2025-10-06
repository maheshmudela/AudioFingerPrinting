#include <iostream>
#include <fstream>
#include <limits>
#include "FPAnalaysis.h"


int main(int argc, char *argv[]) {



   // create class objeect
   FPAnalaysis *fpobj = new FPAnalaysis(argc, argv);

   if (fpobj == NULL) {
	   cout <<"object not created \n";
   } else {

         cout << "obejct is created and start processing";

   }

    fpobj->Process_segment();

   return 0;   


}


