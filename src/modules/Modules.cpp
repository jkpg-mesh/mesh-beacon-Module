/* These lines need to be added in the Modules.cpp file*/

// Existing includes
//... 
// before void setupModules()
#include "modules/ReplyBeaconModule.h"

void setupModules(){
    // Existing module setups
    //...

    // Example: Put your module here
    // new ReplyModule();
    replyBeaconModule = new ReplyBeaconModule();

    // Rest of existing code
    //...
}
