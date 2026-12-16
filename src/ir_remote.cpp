#include "ir_remote.h"
#include "config.h"
#include <IRremote.hpp>

void irInit()
{
    IrReceiver.begin(IR_PIN);
}

const char *keyName(RemoteKey key) {
    switch (key)
    {
    case RemoteKey::OK:
        return "OK";
    case RemoteKey::UP:
        return "UP";
    case RemoteKey::DOWN:
        return "DOWN";
    case RemoteKey::ZERO:
        return "0";
    case RemoteKey::STAR:
        return "*";    
    default:
        return "";
    }
}

RemoteKey irReadKey()
{
    if (!IrReceiver.decode())
    {
        return RemoteKey::NONE;
    }
    uint8_t command = IrReceiver.decodedIRData.command;
    uint8_t flags = IrReceiver.decodedIRData.flags;
    IrReceiver.resume();
    
    if (flags & IRDATA_FLAGS_IS_REPEAT)
    {
        if (command == IR_CMD_UP)
        {
            return RemoteKey::UP;
        }
        if (command == IR_CMD_DOWN)
        {
            return RemoteKey::DOWN;
        }
        return RemoteKey::NONE;
    }
    

    switch (command)
    {
    case IR_CMD_OK:
        return RemoteKey::OK;
    case IR_CMD_UP:
        return RemoteKey::UP;
    case IR_CMD_DOWN:
        return RemoteKey::DOWN;
    case IR_CMD_ZERO:
        return RemoteKey::ZERO;
    case IR_CMD_STAR:
        return RemoteKey::STAR;
    default:
        return RemoteKey::NONE;
    }
}