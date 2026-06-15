#include <vector>
#include <initializer_list>

#include "CCL/cdll.h"
#include "src/crypto/crypto_capl_exports.h"
#include "src/utils/send_can_msg.h"
//
// Created by fanshuhua on 2026/6/4.
//
namespace {

    // 将若干源 vector 合并：最前加版本行，最后加终止行
    std::vector<CAPL_DLL_INFO5> BuildMergedTable(
        std::initializer_list<const std::vector<CAPL_DLL_INFO5>*> sources)
    {
        std::vector<CAPL_DLL_INFO5> table;

        // 最前面加版本行
        CAPL_DLL_INFO5 versionRow = {
            CDLL_VERSION_NAME, (CAPL_FARCALL)CDLL_VERSION, 0, "", "", CAPL_DLL_CDECL, 0xabcd, {CDLL_EXPORT}
        };
        table.push_back(versionRow);

        // 依次追加每个源 vector 的所有条目
        for (const std::vector<CAPL_DLL_INFO5>* src : sources) {
            table.insert(table.end(), src->begin(), src->end());
        }

        // 最后面加终止行
        table.push_back(CAPL_DLL_INFO5{});

        return table;
    }

} // namespace


CAPLEXPORT CAPL_DLL_INFO5* CAPLCDECL caplDllGetTable5(void)
{
    // 在此列表中添加更多源 vector 即可自动合并
    static std::vector<CAPL_DLL_INFO5> merged = BuildMergedTable({
        &Crypto_Export_List,
        &Send_Can_Msg_Export_List,
        // 如需添加新模块，在此追加 &XxxExportList
    });
    return merged.data();
}

CAPLEXPORT CAPL_DLL_INFO5* CAPLPASCAL caplDllGetCallbackTable5(void)
{
    return nullptr;
}