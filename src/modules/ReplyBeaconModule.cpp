#include "ReplyBeaconModule.h"
#include "MeshService.h"
#include "NodeDB.h"
#include "configuration.h"
#include <cstring>

// CommandHandler structures
struct CommandResponse {
    bool doRespond = false;
    // Safe buffer size for Meshtastic text payloads (~200 bytes max)
    char responseMessage[201] = {0};
};

struct CommandEntry {
    const char* name;
    const char* responseFormat;
    bool isDynamic;
};

static const CommandEntry commandTable[] = {
    {"/info", "Welcome to jkpg-mesh.se", false},
    {"/help", "Available commands: /info, /help, /about, /status, /signal", false},
    {"/about", "jkpg-mesh community project using Meshtastic and LoRa this command system implemented on ESP32", false},
    {"/status", "Node running normally", false},
    {"/signal", "You were received Snr: %.2fdB and Rssi: %.0fdBm", true}
};

ReplyBeaconModule *replyBeaconModule;

class CommandHandler {
    public:
    static CommandResponse respondToCommand(const char* message, float rxSnr, float rxRssi) {
        CommandResponse response;
        response.doRespond = false;

        for (const auto& cmd : commandTable) {
            if (strcmp(message, cmd.name) == 0) {
                if (cmd.isDynamic) {
                    // Format dynamic response (e.g., /signal with SNR/RSSI values)
                    snprintf(response.responseMessage, sizeof(response.responseMessage), cmd.responseFormat, rxSnr, rxRssi);
                } else {
                    // Copy static response message with safe bounds checking
                    size_t maxLen = sizeof(response.responseMessage) - 1;
                    strncpy(response.responseMessage, cmd.responseFormat, maxLen);
                    // Null-terminate
                    response.responseMessage[maxLen] = '\0';
                }
                response.doRespond = true;
                break;
            }
        }
        return response;
    }
};

bool ReplyBeaconModule::wantPacket(const meshtastic_MeshPacket *p){
    return MeshService::isTextPayload(p);
}

ProcessMessage ReplyBeaconModule::handleReceived(const meshtastic_MeshPacket &mp){
    // Log received message for debugging
    #if defined(DEBUG_PORT) && !defined(DEBUG_MUTE)
        auto &p = mp.decoded;
        LOG_INFO("ReplyBeacon: Received text msg from=0x%0x, id=0x%x, msg=%.*s", mp.from, mp.id, p.payload.size, p.payload.bytes);
    #endif

    // Extract the text message with safe buffer handling
    char message[244];
    // Calculate safe copy length: don't exceed payload or buffer size
    size_t copyLen = (mp.decoded.payload.size < sizeof(message) - 1) ? mp.decoded.payload.size : sizeof(message) - 1;
    strncpy(message, (const char*)mp.decoded.payload.bytes, copyLen);
    message[copyLen] = '\0'; // Explicitly null-terminate

    // Process the command
    CommandResponse response = CommandHandler::respondToCommand(message, mp.rx_snr, mp.rx_rssi);

    if (response.doRespond) {
        // Allocate a reply packet
        meshtastic_MeshPacket *reply = allocDataPacket();
        if (reply) {
            reply->decoded.portnum = meshtastic_PortNum_TEXT_MESSAGE_APP;
            // Maximum allowed payload size for Meshtastic messages
            const size_t MAX_PAYLOAD = 200;
            size_t msgLen = strlen(response.responseMessage);
            if (msgLen > MAX_PAYLOAD) {
                msgLen = MAX_PAYLOAD;
            }
            strncpy((char*)reply->decoded.payload.bytes, response.responseMessage, msgLen);
            reply->decoded.payload.size = msgLen;
            // Null-terminate for nanopb/protobuf compatibility
            if (reply->decoded.payload.size < sizeof(reply->decoded.payload.bytes)) {
                reply->decoded.payload.bytes[reply->decoded.payload.size] = '\0';
            }

            // Set destination to sender of original message
            reply->to = mp.from;
            reply->from = nodeDB->getNodeNum();

            // Send the reply, check if service is valid
            if (service) {
                service->sendToMesh(reply);
            } else {
                LOG_ERROR("ReplyBeacon: MeshService is null");
                packetPool.release(reply);
            }

            #if defined(DEBUG_PORT) && !defined(DEBUG_MUTE)
                LOG_INFO("ReplyBeacon: Sent response to=0x%0x, msg=%s", reply->to, response.responseMessage);
            #endif
        } else {
            LOG_ERROR("ReplyBeacon: Failed to allocate reply packet");
        }
    }

    // Notify observers of the received message
    notifyObservers(&mp);
    return ProcessMessage::CONTINUE; // Allow other modules to process the packet
}
