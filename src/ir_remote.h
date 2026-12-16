#pragma once

enum class RemoteKey
{
    NONE,
    OK,
    UP,
    DOWN,
    ZERO,
    STAR
};

void irInit();
const char *keyName(RemoteKey key);
RemoteKey irReadKey();