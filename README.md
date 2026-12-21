# CaplUtils

[English](#english) | 简体中文

为 Vector **CANoe / CANalyzer** 编写的 CAPL 扩展 DLL 工程。把 C++ 实现的加密、报文发送等能力封装成 CAPL 可直接调用的函数，通过 CCL/VIA 接口与测量环境集成。

---

## 功能

| 模块 | 说明 | 构建状态 |
| --- | --- | --- |
| [src/crypto/](src/crypto) | 摘要、AES-CBC、HMAC、CMAC、Base64 | 已接入 |
| [src/utils/](src/utils) | CAN 报文周期发送、CAPL 函数句柄、事件分发 | 已接入 |
| [src/file/](src/file) | 文件/目录存在性检查、正则与 glob 检索 | 未接入构建 |
| [src/secoc/](src/secoc) | SecOC 安全报文收发（设计文档见该目录） | 开发中 |

---

## 目录结构

```
CaplUtils/
├── CMakeLists.txt            # 构建配置
├── main.cpp / main.h         # DLL 生命周期与测量事件入口
├── export_table.cpp          # 合并各模块的 CAPL 导出函数表
├── include/
│   ├── CCL/                  # Vector CCL/VIA 头文件与实现
│   ├── cryptopp/             # Crypto++ 头文件
│   └── eventpp/              # eventpp 事件派发库（仅头文件）
├── lib/
│   ├── win32/cryptopp/       # 32 位 Crypto++ 静态库
│   └── x64/cryptopp/         # 64 位 Crypto++ 静态库
└── src/
    ├── crypto/               # 加密模块
    ├── utils/                # 通用工具模块
    ├── file/                 # 文件工具模块
    └── secoc/                # SecOC 模块
```

---

## 环境要求

- **CMake** ≥ 4.2
- **C++20**（`CMAKE_CXX_STANDARD 20`）
- **编译器**：MSVC 或 MinGW
- **目标平台**：Windows x86（win32）或 x64
- **运行时**：MSVC 下使用 `/MT`（静态运行时），与 `cryptlib_*_mt.lib` 对齐

---

## 构建

```powershell
cmake -S . -B build
cmake --build build --config Release
```

也可在 VS Code 中使用 CMake Tools 插件，构建目标为 `CaplUtils`。

**产物**位于 `build/Release/`：

| 目标架构 | 输出文件 |
| --- | --- |
| 32 位 | `CaplUtils_win32.dll` |
| 64 位 | `CaplUtils_x64.dll` |

架构由指针宽度自动选择：32 位链接 `lib/win32`，64 位链接 `lib/x64`，两者不会混用。

> 32 位目标额外使用 [include/CCL/CCL_VC_x86.def](include/CCL/CCL_VC_x86.def)（MinGW 用 `CCL_Mingw_x86.def`）处理 stdcall 名称修饰；64 位目标不需要 def 文件，直接由 `__declspec(dllexport)` 导出。

---

## 在 CAPL 中使用

1. 把生成的 DLL 拷贝到 CANoe/CANalyzer 工程的 `CAPL\DLL` 目录
2. 在 CAPL 节点中声明并调用导出函数

```c
variables
{
  byte key[16] = {0x00,0x11,0x22,0x33,0x44,0x55,0x66,0x77,
                  0x88,0x99,0xAA,0xBB,0xCC,0xDD,0xEE,0xFF};
  byte iv[16];
  byte plain[5] = {0x01,0x02,0x03,0x04,0x05};
  byte cipher[64];
}

on start
{
  long n;
  n = CryptoAes128CbcIso9797M2Encrypt(plain, elcount(plain), key, elcount(key),
                                      iv, elcount(iv), cipher, elcount(cipher));
  if (n < 0) write("encrypt failed: %d", n);
  else       write("ciphertext length = %d", n);
}
```

---

## CAPL 导出函数

导出表由 [export_table.cpp](export_table.cpp) 统一合并，目前包含 `Crypto_Export_List` 与 `Send_Can_Msg_Export_List`。

### Crypto

所有函数遵循同一约定：**返回值 ≥ 0 表示写入 `outBytes` 的字节数，< 0 表示错误码**。`outSize` 必须足够容纳输出。

| 函数 | 说明 | key / iv 长度 | 输出长度 |
| --- | --- | --- | --- |
| `CryptoSha256(input, inputSize, outBytes, outSize)` | SHA-256 摘要 | — | 32 |
| `CryptoMd5(input, inputSize, outBytes, outSize)` | MD5 摘要 | — | 16 |
| `CryptoHmacSha256(input, inputSize, key, keySize, outBytes, outSize)` | HMAC-SHA256 | key 任意非空 | 32 |
| `CryptoCmacAes(input, inputSize, key, keySize, outBytes, outSize)` | CMAC-AES | key 16/24/32 | 16 |
| `CryptoBase64Encode(input, inputSize, outBytes, outSize)` | Base64 编码 | — | 视输入而定 |
| `CryptoBase64Decode(input, inputSize, outBytes, outSize)` | Base64 解码 | — | 视输入而定 |
| `CryptoAesCbcPkcs7Encrypt(plaintext, plaintextSize, key, keySize, iv, ivSize, outBytes, outSize)` | AES-CBC + **PKCS#7** 加密 | key 16/24/32，iv 16 | 见下表 |
| `CryptoAesCbcPkcs7Decrypt(ciphertext, ciphertextSize, key, keySize, iv, ivSize, outBytes, outSize)` | AES-CBC + **PKCS#7** 解密 | key 16/24/32，iv 16 | 明文长度 |
| `CryptoAes128CbcIso9797M2Encrypt(plaintext, plaintextSize, key, keySize, iv, ivSize, outBytes, outSize)` | AES-128-CBC + **ISO9797-1 M2** 加密 | key 16，iv 16 | 见下表 |
| `CryptoAes128CbcIso9797M2Decrypt(ciphertext, ciphertextSize, key, keySize, iv, ivSize, outBytes, outSize)` | AES-128-CBC + **ISO9797-1 M2** 解密 | key 16，iv 16 | 明文长度 |

#### 加密输出长度

密文长度 = **大于明文长度的最小 16 的倍数**，两种填充都至少补一个字节：

| 明文长度 | 密文长度 |
| --- | --- |
| 5 | 16 |
| 16 | 32 |
| 20 | 32 |

### SendCanMsg

返回值 **> 0 表示任务句柄（成功），< 0 表示错误码**。

| 分类 | 函数 |
| --- | --- |
| 任务管理 | `SendCanMsg_AddMsgWithCycle`、`SendCanMsg_AddMsgWithCount`、`SendCanMsg_RegisterMsg`、`SendCanMsg_RemoveMsg`、`SendCanMsg_RemoveAll` |
| 发送控制 | `SendCanMsg_SendOnce`、`SendCanMsg_PauseMsg`、`SendCanMsg_ResumeMsg`、`SendCanMsg_PausedAll`、`SendCanMsg_ResumeAll` |
| 修改 | `SendCanMsg_UpdateMsg`、`SendCanMsg_UpdatePeriod`、`SendCanMsg_UpdateData`、`SendCanMsg_UpdateDataByte`、`SendCanMsg_UpdateFDF`、`SendCanMsg_UpdateBRS` |
| 回调 | `SendCanMsg_SetPreSendGlobalCallback`、`SendCanMsg_SetMsgCallback`、`SendCanMsg_ClearMsgCallback` |
| 查询 | `SendCanMsg_HasMsg` |

详细参数与语义见 [src/utils/send_can_msg.h](src/utils/send_can_msg.h)。

---

## 错误码

通用错误码定义在 [src/utils/error_code.h](src/utils/error_code.h)：

| 值 | 名称 | 含义 |
| --- | --- | --- |
| 1 | `CAPL_UTILS_SUCCESS` | 成功 |
| -1 | `CAPL_UTILS_INVALID_PARAMETER` | 参数错误 |
| -2 | `CAPL_UTILS_EXCEPTION` | 内部异常 |
| -3 | `CAPL_UTILS_BUFFER_TOO_SMALL` | 缓冲区不足 |
| -4 | `CAPL_UTILS_NULL_POINTER` | 空指针 |
| -10 / -11 / -12 | `CAPL_UTILS_TIMER_*` | 定时器创建/设置/取消失败 |
| -20 | `CAPL_UTILS_SEND_ERROR` | 发送失败 |
| -21 | `CAPL_UTILS_INVALID_CHANNEL` | 通道号非法 |
| -22 | `CAPL_UTILS_MSG_ALREADY_EXISTS` | 报文已存在 |
| -23 | `CAPL_UTILS_MSG_NOT_FOUND` | 报文不存在 |
| -30 | `CAPL_UTILS_CALLBACK_NOT_FOUND` | 找不到回调函数 |

Crypto 模块另有独立的 [CryptoErrorCode](src/crypto/crypto_capl_exports.h)：`-1` 参数错误、`-2` 内部异常、`-3` 缓冲区不足；非负值为输出字节数。

---

## 算法备注：PKCS#7 与 ISO9797-1 M2

AES-CBC 的分组和模式相同，区别只在最后一块的填充方式，**两种密文互不通用**，必须与对端一致：

| | PKCS#7 | ISO/IEC 9797-1 Method 2 |
| --- | --- | --- |
| 填充内容 | N 个值为 N 的字节 | `0x80` + 若干 `0x00` |
| 明文长度 = 16 的倍数时 | 补一整块 16 个 `0x10` | 补一整块 `80 00 ... 00` |
| 对应 CAPL 函数 | `CryptoAesCbcPkcs7*` | `CryptoAes128CbcIso9797M2*` |
| 典型对端算法 | JavaCard `ALG_AES_CBC_PKCS5` | JavaCard `ALG_AES_CBC_ISO9797_M2` |

**关于 `AES_128`**：这是密钥长度（128 位 = 16 字节），与数据长度无关，明文可以是任意长度。

**关于 IV**：加解密必须使用相同的 key 与 IV。若由己方设计通信方案，每次加密应生成新的随机 IV 并随密文一起传输；固定 IV 复用会因相同明文产生相同密文而泄露信息。若对端是 JavaCard 且 `Cipher.init()` 未传 IV，其默认 IV 为全 0。

---

## 模块状态

### file（未接入构建）

[src/file/file_utils.cpp](src/file/file_utils.cpp) 已实现但尚未加入 [CMakeLists.txt](CMakeLists.txt) 的源文件列表，也未并入导出表，当前不会编译进 DLL：

- `FileUtils_Exists(path)` — 检查文件或目录是否存在
- `FileUtils_FindByRegex(directory, pattern, recursive)` — 按正则检索
- `FileUtils_FindByGlob(directory, pattern, recursive)` — 按 glob 通配符检索

如需启用，把它加入 `GENERAL_COMP_SOURCES`，并在 [export_table.cpp](export_table.cpp) 的 `BuildMergedTable` 参数中追加 `&File_Utils_Export_List`。

### secoc（开发中）

[src/secoc/](src/secoc) 是 SecOC 安全报文收发模块，目前只有头文件与设计文档，实现尚未完成。设计资料：

- [src/secoc/Framework_Design.md](src/secoc/Framework_Design.md) — 框架设计与待办清单
- [src/secoc/SecOC_Knowledge.md](src/secoc/SecOC_Knowledge.md) — 背景知识

---

## 第三方依赖

| 依赖 | 用途 | 形式 |
| --- | --- | --- |
| [Crypto++](https://www.cryptopp.com/) | 加密算法实现 | 静态库（`lib/<arch>/cryptopp/`）+ 头文件（`include/cryptopp/`） |
| CCL / VIA | Vector CANoe/CANalyzer 扩展接口 | 头文件 + 源码（[include/CCL/](include/CCL)） |
| [eventpp](https://github.com/wqking/eventpp) | 事件派发 | 仅头文件（`include/eventpp/`） |

---
---

<a id="english"></a>

# CaplUtils (English)

A CAPL extension DLL project for Vector **CANoe / CANalyzer**. It wraps C++ implementations of cryptography, message transmission and other utilities as functions callable directly from CAPL, integrating with the measurement environment through the CCL/VIA interface.

## Features

| Module | Description | Build status |
| --- | --- | --- |
| [src/crypto/](src/crypto) | Digests, AES-CBC, HMAC, CMAC, Base64 | Wired in |
| [src/utils/](src/utils) | Cyclic CAN transmission, CAPL function handles, event dispatch | Wired in |
| [src/file/](src/file) | File/directory existence checks, regex and glob search | Not wired in |
| [src/secoc/](src/secoc) | SecOC secured message send/receive (design docs in that folder) | In development |

## Requirements

- **CMake** ≥ 4.2
- **C++20**
- **Compiler**: MSVC or MinGW
- **Target**: Windows x86 (win32) or x64
- **Runtime**: `/MT` under MSVC, matching `cryptlib_*_mt.lib`

## Build

```powershell
cmake -S . -B build
cmake --build build --config Release
```

Or use the VS Code CMake Tools extension and build the `CaplUtils` target.

Outputs land in `build/Release/` as `CaplUtils_win32.dll` (32-bit) or `CaplUtils_x64.dll` (64-bit). The architecture is picked automatically from the pointer width, linking `lib/win32` or `lib/x64` accordingly.

32-bit targets additionally use [include/CCL/CCL_VC_x86.def](include/CCL/CCL_VC_x86.def) (or `CCL_Mingw_x86.def` for MinGW) for stdcall name decoration; 64-bit targets need no def file and export via `__declspec(dllexport)`.

## Usage from CAPL

Copy the DLL into the `CAPL\DLL` folder of your CANoe/CANalyzer project, then declare and call the exported functions:

```c
variables
{
  byte key[16] = {0x00,0x11,0x22,0x33,0x44,0x55,0x66,0x77,
                  0x88,0x99,0xAA,0xBB,0xCC,0xDD,0xEE,0xFF};
  byte iv[16];
  byte plain[5] = {0x01,0x02,0x03,0x04,0x05};
  byte cipher[64];
}

on start
{
  long n;
  n = CryptoAes128CbcIso9797M2Encrypt(plain, elcount(plain), key, elcount(key),
                                      iv, elcount(iv), cipher, elcount(cipher));
  if (n < 0) write("encrypt failed: %d", n);
  else       write("ciphertext length = %d", n);
}
```

## Exported CAPL functions

The export table is merged in [export_table.cpp](export_table.cpp) and currently contains `Crypto_Export_List` and `Send_Can_Msg_Export_List`.

### Crypto

Every function follows the same convention: **a return value ≥ 0 is the number of bytes written to `outBytes`, and a negative value is an error code**. `outSize` must be large enough for the output.

| Function | Description | key / iv length | Output length |
| --- | --- | --- | --- |
| `CryptoSha256(input, inputSize, outBytes, outSize)` | SHA-256 digest | — | 32 |
| `CryptoMd5(input, inputSize, outBytes, outSize)` | MD5 digest | — | 16 |
| `CryptoHmacSha256(input, inputSize, key, keySize, outBytes, outSize)` | HMAC-SHA256 | any non-empty key | 32 |
| `CryptoCmacAes(input, inputSize, key, keySize, outBytes, outSize)` | CMAC-AES | key 16/24/32 | 16 |
| `CryptoBase64Encode(input, inputSize, outBytes, outSize)` | Base64 encode | — | varies |
| `CryptoBase64Decode(input, inputSize, outBytes, outSize)` | Base64 decode | — | varies |
| `CryptoAesCbcPkcs7Encrypt(plaintext, plaintextSize, key, keySize, iv, ivSize, outBytes, outSize)` | AES-CBC + **PKCS#7** encrypt | key 16/24/32, iv 16 | see below |
| `CryptoAesCbcPkcs7Decrypt(ciphertext, ciphertextSize, key, keySize, iv, ivSize, outBytes, outSize)` | AES-CBC + **PKCS#7** decrypt | key 16/24/32, iv 16 | plaintext length |
| `CryptoAes128CbcIso9797M2Encrypt(plaintext, plaintextSize, key, keySize, iv, ivSize, outBytes, outSize)` | AES-128-CBC + **ISO9797-1 M2** encrypt | key 16, iv 16 | see below |
| `CryptoAes128CbcIso9797M2Decrypt(ciphertext, ciphertextSize, key, keySize, iv, ivSize, outBytes, outSize)` | AES-128-CBC + **ISO9797-1 M2** decrypt | key 16, iv 16 | plaintext length |

The ciphertext length is the **smallest multiple of 16 greater than the plaintext length**; both paddings add at least one byte:

| Plaintext length | Ciphertext length |
| --- | --- |
| 5 | 16 |
| 16 | 32 |
| 20 | 32 |

### SendCanMsg

A return value **> 0 is a task handle (success), and < 0 is an error code**.

| Category | Functions |
| --- | --- |
| Task management | `SendCanMsg_AddMsgWithCycle`, `SendCanMsg_AddMsgWithCount`, `SendCanMsg_RegisterMsg`, `SendCanMsg_RemoveMsg`, `SendCanMsg_RemoveAll` |
| Transmission control | `SendCanMsg_SendOnce`, `SendCanMsg_PauseMsg`, `SendCanMsg_ResumeMsg`, `SendCanMsg_PausedAll`, `SendCanMsg_ResumeAll` |
| Update | `SendCanMsg_UpdateMsg`, `SendCanMsg_UpdatePeriod`, `SendCanMsg_UpdateData`, `SendCanMsg_UpdateDataByte`, `SendCanMsg_UpdateFDF`, `SendCanMsg_UpdateBRS` |
| Callbacks | `SendCanMsg_SetPreSendGlobalCallback`, `SendCanMsg_SetMsgCallback`, `SendCanMsg_ClearMsgCallback` |
| Query | `SendCanMsg_HasMsg` |

See [src/utils/send_can_msg.h](src/utils/send_can_msg.h) for parameters and semantics.

## Error codes

Common codes are defined in [src/utils/error_code.h](src/utils/error_code.h):

| Value | Name | Meaning |
| --- | --- | --- |
| 1 | `CAPL_UTILS_SUCCESS` | Success |
| -1 | `CAPL_UTILS_INVALID_PARAMETER` | Invalid parameter |
| -2 | `CAPL_UTILS_EXCEPTION` | Internal exception |
| -3 | `CAPL_UTILS_BUFFER_TOO_SMALL` | Buffer too small |
| -4 | `CAPL_UTILS_NULL_POINTER` | Null pointer |
| -10 / -11 / -12 | `CAPL_UTILS_TIMER_*` | Timer create/set/cancel failed |
| -20 | `CAPL_UTILS_SEND_ERROR` | Send failed |
| -21 | `CAPL_UTILS_INVALID_CHANNEL` | Invalid channel |
| -22 | `CAPL_UTILS_MSG_ALREADY_EXISTS` | Message already exists |
| -23 | `CAPL_UTILS_MSG_NOT_FOUND` | Message not found |
| -30 | `CAPL_UTILS_CALLBACK_NOT_FOUND` | Callback function not found |

The Crypto module has its own [CryptoErrorCode](src/crypto/crypto_capl_exports.h): `-1` invalid argument, `-2` internal exception, `-3` buffer too small; non-negative values are output byte counts.

## Algorithm note: PKCS#7 vs ISO9797-1 M2

AES-CBC shares the same block cipher and mode; the two differ only in the final-block padding, and **their ciphertexts are not interchangeable**:

| | PKCS#7 | ISO/IEC 9797-1 Method 2 |
| --- | --- | --- |
| Padding bytes | N bytes each of value N | `0x80` followed by `0x00` bytes |
| When plaintext length is a multiple of 16 | adds a full block of 16 × `0x10` | adds a full block `80 00 ... 00` |
| CAPL functions | `CryptoAesCbcPkcs7*` | `CryptoAes128CbcIso9797M2*` |
| Typical peer algorithm | JavaCard `ALG_AES_CBC_PKCS5` | JavaCard `ALG_AES_CBC_ISO9797_M2` |

**About `AES_128`**: this is the key length (128 bits = 16 bytes), unrelated to the data length — plaintext may be any length.

**About the IV**: encryption and decryption must use the same key and IV. If you design the protocol yourself, generate a fresh random IV for each encryption and transmit it alongside the ciphertext; reusing a fixed IV lets identical plaintext produce identical ciphertext and leaks information. On JavaCard, calling `Cipher.init()` without an IV defaults to an all-zero IV.

## Module status

### file (not wired into the build)

[src/file/file_utils.cpp](src/file/file_utils.cpp) is implemented but is not yet listed in [CMakeLists.txt](CMakeLists.txt), nor merged into the export table, so it is not compiled into the DLL:

- `FileUtils_Exists(path)` — check whether a file or directory exists
- `FileUtils_FindByRegex(directory, pattern, recursive)` — regex search
- `FileUtils_FindByGlob(directory, pattern, recursive)` — glob wildcard search

To enable it, add the source to `GENERAL_COMP_SOURCES` and append `&File_Utils_Export_List` to the `BuildMergedTable` call in [export_table.cpp](export_table.cpp).

### secoc (in development)

[src/secoc/](src/secoc) is the SecOC secured message module. It currently holds headers and design documents only; the implementation is not finished:

- [src/secoc/Framework_Design.md](src/secoc/Framework_Design.md) — framework design and TODO list
- [src/secoc/SecOC_Knowledge.md](src/secoc/SecOC_Knowledge.md) — background knowledge

## Third-party dependencies

| Dependency | Purpose | Form |
| --- | --- | --- |
| [Crypto++](https://www.cryptopp.com/) | Cryptographic algorithms | Static libs in `lib/<arch>/cryptopp/`, headers in `include/cryptopp/` |
| CCL / VIA | Vector CANoe/CANalyzer extension interface | Headers and source in [include/CCL/](include/CCL) |
| [eventpp](https://github.com/wqking/eventpp) | Event dispatch | Header-only, in `include/eventpp/` |
