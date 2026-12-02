#include "PhotoModeNpcPatch.hpp"

void App::PhotoModeNpcPatch::OnBootstrap()
{
    bool success = true;

    {
        auto& code = Core::RawPtr<Red::AddressLib::PhotoModeSystem_ProcessAttribute, uint8_t[0x8000]>::Ref();
        uint8_t op[] = {0x41, 0x8D, 0x40, 0xFE, 0x83, 0xF8, 0x32};

        DWORD oldProtect = 0;
        VirtualProtect(code, sizeof(code), PAGE_EXECUTE_WRITECOPY, &oldProtect);

        auto it = std::search(std::begin(code), std::end(code), std::begin(op), std::end(op));
        if (it != std::end(code))
        {
            auto last = it + sizeof(op) - 1;

            *(last) = 0xFF;

            if (*(last + 1) == 0x0F && *(last + 2) == 0x87)
            {
                for (auto i = 1; i <= 6; ++i)
                {
                    *(last + i) = 0x90;
                }
            }
        }
        else
        {
            success = false;
        }

        VirtualProtect(code, sizeof(code), oldProtect, nullptr);
    }

    {
        auto& code = Core::RawPtr<Red::AddressLib::PhotoModeSystem_RefreshUIOptions, uint8_t[0x4000]>::Ref();
        uint8_t op[] = {0x8D, 0x43, 0x02, 0x83, 0xF8, 0x2A};

        DWORD oldProtect = 0;
        VirtualProtect(code, sizeof(code), PAGE_EXECUTE_WRITECOPY, &oldProtect);

        auto it = std::search(std::begin(code), std::end(code), std::begin(op), std::end(op));
        if (it != std::end(code))
        {
            auto last = it + sizeof(op) - 1;

            *(last) = 0xFF;

            if (*(last + 1) == 0x73)
            {
                for (auto i = 1; i <= 2; ++i)
                {
                    *(last + i) = 0x90;
                }
            }
        }
        else
        {
            success = false;
        }

        VirtualProtect(code, sizeof(code), oldProtect, nullptr);
    }

    if (success)
    {
        LogInfo("Photo Mode NPC limit patch is successfully applied.");
    }
    else
    {
        LogWarning("Photo Mode NPC limit patch is not applied, expected pattern was not found.");
    }
}
