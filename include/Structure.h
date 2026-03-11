#pragma once

#include <vector>

namespace Structure {
    class SkinFuncs
    {
        private:
            std::vector<int> playerTextures;
        public:
            SkinFuncs(unsigned int size);
            ~SkinFuncs();

            void AssignPlayerTexture(unsigned int playerid, int textureid);
            int GetPlayerTexture(unsigned int playerid);
    };
    extern SkinFuncs* oSkinFuncs;
}