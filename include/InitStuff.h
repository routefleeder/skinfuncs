#pragma once

namespace PluginInitialize {
    void InitializeCNetGame();
    // void RegisterRPCHooks();
    void RegisterHooks();

    static char rpcId = 242;
    extern void *opSendRPCWorldPlayerAdd;
}