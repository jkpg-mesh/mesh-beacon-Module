//----------------------------------------------------------------------
// Funcion: ReplyBeaconModule
// Author: JohanV
// Date: November 2025
// Description: Module to handle automated replies to text messages recieved over radio
//----------------------------------------------------------------------

#pragma once
#include "Observer.h"
#include "SinglePortModule.h"

class ReplyBeaconModule : public SinglePortModule, public Observable<const meshtastic_MeshPacket *>
{
public:
    /** Constructor
     * name is for debugging output
     */
    ReplyBeaconModule() : SinglePortModule("ReplyReacon", meshtastic_PortNum_TEXT_MESSAGE_APP) {}

protected:
    /** Called to handle a particular incoming message **/
    virtual ProcessMessage handleReceived(const meshtastic_MeshPacket &mp) override;

    /** Called to determine if this module wants to handle the packet
     * @return true if the module wants to handle the packet, false otherwise
     */
    virtual bool wantPacket(const meshtastic_MeshPacket *p) override;
};

extern ReplyBeaconModule *replyBeaconModule;