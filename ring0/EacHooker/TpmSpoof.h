#pragma once
#include <ntddk.h>
#include <ntdef.h>
#include <wdf.h>
#include "EacDriver.h"

// TPM Spoofing Module

// TPM MMIO registers (Intel TPM 2.0)
#define TPM_MMIO_BASE               0xFED40000
#define TPM_TPM_REG                 0x0000
#define TPM_TPM_DID_VID             0x0000
#define TPM_TPM_RID                 0x0004
#define TPM_TPM_INTF_CAP            0x0008
#define TPM_TPM_STS                   0x0018
#define TPM_TPM_DATA_FIFO             0x0024
#define TPM_TPM_DATA_FIFO_0           0x0024
#define TPM_TPM_DATA_FIFO_1           0x0028
#define TPM_TPM_DATA_FIFO_2           0x002C
#define TPM_TPM_DATA_FIFO_3           0x0030
#define TPM_TPM_DATA_FIFO_4           0x0034
#define TPM_TPM_DATA_FIFO_5           0x0038
#define TPM_TPM_DATA_FIFO_6           0x003C
#define TPM_TPM_DATA_FIFO_7           0x0040
#define TPM_TPM_DATA_FIFO_8           0x0044
#define TPM_TPM_DATA_FIFO_15          0x0054
#define TPM_TPM_DATA_FIFO_16          0x0058
#define TPM_TPM_DATA_FIFO_17          0x005C
#define TPM_TPM_DATA_FIFO_18          0x0060
#define TPM_TPM_DATA_FIFO_19          0x0064
#define TPM_TPM_DATA_FIFO_20          0x0068
#define TPM_TPM_DATA_FIFO_21          0x006C
#define TPM_TPM_DATA_FIFO_22          0x0070
#define TPM_TPM_DATA_FIFO_23          0x0074
#define TPM_TPM_DATA_FIFO_24          0x0078
#define TPM_TPM_DATA_FIFO_25          0x007C
#define TPM_TPM_DATA_FIFO_26          0x0080
#define TPM_TPM_DATA_FIFO_27          0x0084
#define TPM_TPM_DATA_FIFO_28          0x0088
#define TPM_TPM_DATA_FIFO_29          0x008C
#define TPM_TPM_DATA_FIFO_30          0x0090
#define TPM_TPM_DATA_FIFO_31          0x0094
#define TPM_TPM_DATA_FIFO_32          0x0098
#define TPM_TPM_DATA_FIFO_33          0x009C
#define TPM_TPM_DATA_FIFO_34          0x00A0
#define TPM_TPM_DATA_FIFO_35          0x00A4
#define TPM_TPM_DATA_FIFO_36          0x00A8
#define TPM_TPM_DATA_FIFO_37          0x00AC
#define TPM_TPM_DATA_FIFO_38          0x00B0
#define TPM_TPM_DATA_FIFO_39          0x00B4
#define TPM_TPM_DATA_FIFO_40          0x00B8
#define TPM_TPM_DATA_FIFO_41          0x00BC
#define TPM_TPM_DATA_FIFO_42          0x00C0
#define TPM_TPM_DATA_FIFO_43          0x00C4
#define TPM_TPM_DATA_FIFO_44          0x00C8
#define TPM_TPM_DATA_FIFO_45          0x00CC
#define TPM_TPM_DATA_FIFO_46          0x00D0
#define TPM_TPM_DATA_FIFO_47          0x00D4
#define TPM_TPM_DATA_FIFO_48          0x00D8
#define TPM_TPM_DATA_FIFO_49          0x00DC
#define TPM_TPM_DATA_FIFO_50          0x00E0
#define TPM_TPM_DATA_FIFO_51          0x00E4
#define TPM_TPM_DATA_FIFO_52          0x00E8
#define TPM_TPM_DATA_FIFO_53          0x00EC
#define TPM_TPM_DATA_FIFO_54          0x00F0
#define TPM_TPM_DATA_FIFO_55          0x00F4
#define TPM_TPM_DATA_FIFO_56          0x00F8
#define TPM_TPM_DATA_FIFO_57          0x00FC
#define TPM_TPM_DATA_FIFO_58          0x0100
#define TPM_TPM_DATA_FIFO_59          0x0104
#define TPM_TPM_DATA_FIFO_60          0x0108
#define TPM_TPM_DATA_FIFO_61          0x010C
#define TPM_TPM_DATA_FIFO_62          0x0110
#define TPM_TPM_DATA_FIFO_63          0x0114
#define TPM_TPM_DATA_FIFO_64          0x0118
#define TPM_TPM_DATA_FIFO_65          0x011C
#define TPM_TPM_DATA_FIFO_66          0x0120
#define TPM_TPM_DATA_FIFO_67          0x0124
#define TPM_TPM_DATA_FIFO_68          0x0128
#define TPM_TPM_DATA_FIFO_69          0x012C
#define TPM_TPM_DATA_FIFO_70          0x0130
#define TPM_TPM_DATA_FIFO_71          0x0134
#define TPM_TPM_DATA_FIFO_72          0x0138
#define TPM_TPM_DATA_FIFO_73          0x013C
#define TPM_TPM_DATA_FIFO_74          0x0140
#define TPM_TPM_DATA_FIFO_75          0x0144
#define TPM_TPM_DATA_FIFO_76          0x0148
#define TPM_TPM_DATA_FIFO_77          0x014C
#define TPM_TPM_DATA_FIFO_78          0x0150
#define TPM_TPM_DATA_FIFO_79          0x0154
#define TPM_TPM_DATA_FIFO_80          0x0158
#define TPM_TPM_DATA_FIFO_81          0x015C
#define TPM_TPM_DATA_FIFO_82          0x0160
#define TPM_TPM_DATA_FIFO_83          0x0164
#define TPM_TPM_DATA_FIFO_84          0x0168
#define TPM_TPM_DATA_FIFO_85          0x016C
#define TPM_TPM_DATA_FIFO_86          0x0170
#define TPM_TPM_DATA_FIFO_87          0x0174
#define TPM_TPM_DATA_FIFO_88          0x0178
#define TPM_TPM_DATA_FIFO_89          0x017C
#define TPM_TPM_DATA_FIFO_90          0x0180
#define TPM_TPM_DATA_FIFO_91          0x0184
#define TPM_TPM_DATA_FIFO_92          0x0188
#define TPM_TPM_DATA_FIFO_93          0x018C
#define TPM_TPM_DATA_FIFO_94          0x0190
#define TPM_TPM_DATA_FIFO_95          0x0194
#define TPM_TPM_DATA_FIFO_96          0x0198
#define TPM_TPM_DATA_FIFO_97          0x019C
#define TPM_TPM_DATA_FIFO_98          0x01A0
#define TPM_TPM_DATA_FIFO_99          0x01A4
#define TPM_TPM_DATA_FIFO_100         0x01A8
#define TPM_TPM_DATA_FIFO_101         0x01AC
#define TPM_TPM_DATA_FIFO_102         0x01B0
#define TPM_TPM_DATA_FIFO_103         0x01B4
#define TPM_TPM_DATA_FIFO_104         0x01B8
#define TPM_TPM_DATA_FIFO_105         0x01BC
#define TPM_TPM_DATA_FIFO_106         0x01C0
#define TPM_TPM_DATA_FIFO_107         0x01C4
#define TPM_TPM_DATA_FIFO_108         0x01C8
#define TPM_TPM_DATA_FIFO_109         0x01CC
#define TPM_TPM_DATA_FIFO_110         0x01D0
#define TPM_TPM_DATA_FIFO_111         0x01D4
#define TPM_TPM_DATA_FIFO_112         0x01D8
#define TPM_TPM_DATA_FIFO_113         0x01DC
#define TPM_TPM_DATA_FIFO_114         0x01E0
#define TPM_TPM_DATA_FIFO_115         0x01E4
#define TPM_TPM_DATA_FIFO_116         0x01E8
#define TPM_TPM_DATA_FIFO_117         0x01EC
#define TPM_TPM_DATA_FIFO_118         0x01F0
#define TPM_TPM_DATA_FIFO_119         0x01F4
#define TPM_TPM_DATA_FIFO_120         0x01F8
#define TPM_TPM_DATA_FIFO_121         0x01FC
#define TPM_TPM_DATA_FIFO_122         0x0200
#define TPM_TPM_DATA_FIFO_123         0x0204
#define TPM_TPM_DATA_FIFO_124         0x0208
#define TPM_TPM_DATA_FIFO_125         0x020C
#define TPM_TPM_DATA_FIFO_126         0x0210
#define TPM_TPM_DATA_FIFO_127         0x0214
#define TPM_TPM_DATA_FIFO_128         0x0218
#define TPM_TPM_DATA_FIFO_129         0x021C
#define TPM_TPM_DATA_FIFO_130         0x0220
#define TPM_TPM_DATA_FIFO_131         0x0224
#define TPM_TPM_DATA_FIFO_132         0x0228
#define TPM_TPM_DATA_FIFO_133         0x022C
#define TPM_TPM_DATA_FIFO_134         0x0230
#define TPM_TPM_DATA_FIFO_135         0x0234
#define TPM_TPM_DATA_FIFO_136         0x0238
#define TPM_TPM_DATA_FIFO_137         0x023C
#define TPM_TPM_DATA_FIFO_138         0x0240
#define TPM_TPM_DATA_FIFO_139         0x0244
#define TPM_TPM_DATA_FIFO_140         0x0248
#define TPM_TPM_DATA_FIFO_141         0x024C
#define TPM_TPM_DATA_FIFO_142         0x0250
#define TPM_TPM_DATA_FIFO_143         0x0254
#define TPM_TPM_DATA_FIFO_144         0x0258
#define TPM_TPM_DATA_FIFO_145         0x025C
#define TPM_TPM_DATA_FIFO_146         0x0260
#define TPM_TPM_DATA_FIFO_147         0x0264
#define TPM_TPM_DATA_FIFO_148         0x0268
#define TPM_TPM_DATA_FIFO_149         0x026C
#define TPM_TPM_DATA_FIFO_150         0x0270
#define TPM_TPM_DATA_FIFO_151         0x0274
#define TPM_TPM_DATA_FIFO_152         0x0278
#define TPM_TPM_DATA_FIFO_153         0x027C
#define TPM_TPM_DATA_FIFO_154         0x0280
#define TPM_TPM_DATA_FIFO_155         0x0284
#define TPM_TPM_DATA_FIFO_156         0x0288
#define TPM_TPM_DATA_FIFO_157         0x028C
#define TPM_TPM_DATA_FIFO_158         0x0290
#define TPM_TPM_DATA_FIFO_159         0x0294
#define TPM_TPM_DATA_FIFO_160         0x0298
#define TPM_TPM_DATA_FIFO_161         0x029C
#define TPM_TPM_DATA_FIFO_162         0x02A0
#define TPM_TPM_DATA_FIFO_163         0x02A4
#define TPM_TPM_DATA_FIFO_164         0x02A8
#define TPM_TPM_DATA_FIFO_165         0x02AC
#define TPM_TPM_DATA_FIFO_166         0x02B0
#define TPM_TPM_DATA_FIFO_167         0x02B4
#define TPM_TPM_DATA_FIFO_168         0x02B8
#define TPM_TPM_DATA_FIFO_169         0x02BC
#define TPM_TPM_DATA_FIFO_170         0x02C0
#define TPM_TPM_DATA_FIFO_171         0x02C4
#define TPM_TPM_DATA_FIFO_172         0x02C8
#define TPM_TPM_DATA_FIFO_173         0x02CC
#define TPM_TPM_DATA_FIFO_174         0x02D0
#define TPM_TPM_DATA_FIFO_175         0x02D4
#define TPM_TPM_DATA_FIFO_176         0x02D8
#define TPM_TPM_DATA_FIFO_177         0x02DC
#define TPM_TPM_DATA_FIFO_178         0x02E0
#define TPM_TPM_DATA_FIFO_179         0x02E4
#define TPM_TPM_DATA_FIFO_180         0x02E8
#define TPM_TPM_DATA_FIFO_181         0x02EC
#define TPM_TPM_DATA_FIFO_182         0x02F0
#define TPM_TPM_DATA_FIFO_183         0x02F4
#define TPM_TPM_DATA_FIFO_184         0x02F8
#define TPM_TPM_DATA_FIFO_185         0x02FC
#define TPM_TPM_DATA_FIFO_186         0x0300
#define TPM_TPM_DATA_FIFO_187         0x0304
#define TPM_TPM_DATA_FIFO_188         0x0308
#define TPM_TPM_DATA_FIFO_189         0x030C
#define TPM_TPM_DATA_FIFO_190         0x0310
#define TPM_TPM_DATA_FIFO_191         0x0314
#define TPM_TPM_DATA_FIFO_192         0x0318
#define TPM_TPM_DATA_FIFO_193         0x031C
#define TPM_TPM_DATA_FIFO_194         0x0320
#define TPM_TPM_DATA_FIFO_195         0x0324
#define TPM_TPM_DATA_FIFO_196         0x0328
#define TPM_TPM_DATA_FIFO_197         0x032C
#define TPM_TPM_DATA_FIFO_198         0x0330
#define TPM_TPM_DATA_FIFO_199         0x0334
#define TPM_TPM_DATA_FIFO_200         0x0338
#define TPM_TPM_DATA_FIFO_201         0x033C
#define TPM_TPM_DATA_FIFO_202         0x0340
#define TPM_TPM_DATA_FIFO_203         0x0344
#define TPM_TPM_DATA_FIFO_204         0x0348
#define TPM_TPM_DATA_FIFO_205         0x034C
#define TPM_TPM_DATA_FIFO_206         0x0350
#define TPM_TPM_DATA_FIFO_207         0x0354
#define TPM_TPM_DATA_FIFO_208         0x0358
#define TPM_TPM_DATA_FIFO_209         0x035C
#define TPM_TPM_DATA_FIFO_210         0x0360
#define TPM_TPM_DATA_FIFO_211         0x0364
#define TPM_TPM_DATA_FIFO_212         0x0368
#define TPM_TPM_DATA_FIFO_213         0x036C
#define TPM_TPM_DATA_FIFO_214         0x0370
#define TPM_TPM_DATA_FIFO_215         0x0374
#define TPM_TPM_DATA_FIFO_216         0x0378
#define TPM_TPM_DATA_FIFO_217         0x037C
#define TPM_TPM_DATA_FIFO_218         0x0380
#define TPM_TPM_DATA_FIFO_219         0x0384
#define TPM_TPM_DATA_FIFO_220         0x0388
#define TPM_TPM_DATA_FIFO_221         0x038C
#define TPM_TPM_DATA_FIFO_222         0x0390
#define TPM_TPM_DATA_FIFO_223         0x0394
#define TPM_TPM_DATA_FIFO_224         0x0398
#define TPM_TPM_DATA_FIFO_225         0x039C
#define TPM_TPM_DATA_FIFO_226         0x03A0
#define TPM_TPM_DATA_FIFO_227         0x03A4
#define TPM_TPM_DATA_FIFO_228         0x03A8
#define TPM_TPM_DATA_FIFO_229         0x03AC
#define TPM_TPM_DATA_FIFO_230         0x03B0
#define TPM_TPM_DATA_FIFO_231         0x03B4
#define TPM_TPM_DATA_FIFO_232         0x03B8
#define TPM_TPM_DATA_FIFO_233         0x03BC
#define TPM_TPM_DATA_FIFO_234         0x03C0
#define TPM_TPM_DATA_FIFO_235         0x03C4
#define TPM_TPM_DATA_FIFO_236         0x03C8
#define TPM_TPM_DATA_FIFO_237         0x03CC
#define TPM_TPM_DATA_FIFO_238         0x03D0
#define TPM_TPM_DATA_FIFO_239         0x03D4
#define TPM_TPM_DATA_FIFO_240         0x03D8
#define TPM_TPM_DATA_FIFO_241         0x03DC
#define TPM_TPM_DATA_FIFO_242         0x03E0
#define TPM_TPM_DATA_FIFO_243         0x03E4
#define TPM_TPM_DATA_FIFO_244         0x03E8
#define TPM_TPM_DATA_FIFO_245         0x03EC
#define TPM_TPM_DATA_FIFO_246         0x03F0
#define TPM_TPM_DATA_FIFO_247         0x03F4
#define TPM_TPM_DATA_FIFO_248         0x03F8
#define TPM_TPM_DATA_FIFO_249         0x03FC
#define TPM_TPM_DATA_FIFO_250         0x0400
#define TPM_TPM_DATA_FIFO_251         0x0404
#define TPM_TPM_DATA_FIFO_252         0x0408
#define TPM_TPM_DATA_FIFO_253         0x040C
#define TPM_TPM_DATA_FIFO_254         0x0410
#define TPM_TPM_DATA_FIFO_255         0x0414

// TPM Command codes
#define TPM2_ST_NO_SESSIONS         0x8001
#define TPM2_ST_SESSIONS            0x8002
#define TPM2_CC_PCR_READ            0x0000017E
#define TPM2_CC_PCR_EXTEND          0x00000182
#define TPM2_CC_HMAC_START          0x00000183
#define TPM2_CC_SEQUENCE_UPDATE     0x00000186
#define TPM2_CC_SEQUENCE_COMPLETE   0x00000187
#define TPM2_CC_SEQUENCE_ABORT      0x00000188
#define TPM2_CC_HMAC_FINISH         0x00000189
#define TPM2_CC_PCR_AUTH_UPDATE     0x0000018A
#define TPM2_CC_PCR_SET_AUTH_POLICY 0x0000018B
#define TPM2_CC_PCR_SET_AUTH_VALUE  0x0000018C
#define TPM2_CC_PCR_LOCK            0x0000018D
#define TPM2_CC_PCR_COUNTER_UPDATE  0x0000018E
#define TPM2_CC_PCR_SET_TAGGED_PCR  0x0000018F
#define TPM2_CC_PCR_SELECT_TAGGED_PCR 0x00000190

// TPM Response codes
#define TPM2_RC_SUCCESS               0x00000000
#define TPM2_RC_HASH                  0x000000A7
#define TPM2_RC_HMAC                  0x000000A9
#define TPM2_RC_DISABLED              0x00000116
#define TPM2_RC_EXHAUSTED             0x00000191
#define TPM2_RC_AUTH_MISSING          0x00000192
#define TPM2_RC_POLICY                0x00000193
#define TPM2_RC_PCR                   0x00000194
#define TPM2_RC_PCR_CHANGED           0x00000195
#define TPM2_RC_UPGRADE               0x00000196
#define TPM2_RC_TOO_MANY_CONTEXTS     0x00000197
#define TPM2_RC_AUTH_UNAVAILABLE      0x00000198
#define TPM2_RC_REBOOT                0x00000199
#define TPM2_RC_UNBALANCED            0x0000019A
#define TPM2_RC_COMMAND_CODE          0x0000019B
#define TPM2_RC_AUTHSIZE              0x0000019C
#define TPM2_RC_AUTH_CONTEXT          0x0000019D
#define TPM2_RC_NV_OFFSET             0x0000019E
#define TPM2_RC_NV_AUTH               0x0000019F
#define TPM2_RC_NV_SIZE               0x000001A0
#define TPM2_RC_NV_SPACE              0x000001A1
#define TPM2_RC_NV_PROTECTED          0x000001A2
#define TPM2_RC_NV_INIT               0x000001A3
#define TPM2_RC_NV_UNINITIALIZED      0x000001A4
#define TPM2_RC_NV_SPACE_DEPLETED     0x000001A5
#define TPM2_RC_NV_WRITE_LOCKED       0x000001A6
#define TPM2_RC_NV_WRITE_PENDING      0x000001A7
#define TPM2_RC_NV_CAPACITY           0x000001A8
#define TPM2_RC_NV_RANGE              0x000001A9

// TPM Vendor IDs
#define TPM_VID_INTEL                 0x8086
#define TPM_VID_AMD                   0x1022
#define TPM_VID_ARM                   0x414D
#define TPM_VID_SAMSUNG               0x144D
#define TPM_VID_WINBOND               0x1050
#define TPM_VID_STM                   0x104A

// TPM Interface Types
#define TPM_INTF_TIS                  0x0001
#define TPM_INTF_FIFO                 0x0002
#define TPM_INTF_CRB                  0x0003
#define TPM_INTF_MMIO                 0x0004

// TPM Capability flags
#define TPM_CAP_FLAG_V1_2             0x00000001
#define TPM_CAP_FLAG_V2               0x00000002
#define TPM_CAP_FLAG_DECRYPT          0x00000010
#define TPM_CAP_FLAG_ENCRYPT          0x00000020
#define TPM_CAP_FLAG_HMAC             0x00000040
#define TPM_CAP_FLAG_RSA              0x00000080
#define TPM_CAP_FLAG_SHA              0x00000100
#define TPM_CAP_FLAG_PCR_CHANGE       0x00000200
#define TPM_CAP_FLAG_HWRNG            0x00000400
#define TPM_CAP_FLAG_OUTPUT           0x00000800
#define TPM_CAP_FLAG_DEBUG            0x00001000
#define TPM_CAP_FLAG_COUNTER          0x00002000
#define TPM_CAP_FLAG_NV               0x00004000
#define TPM_CAP_FLAG_NV_WRITE_ONCE    0x00008000
#define TPM_CAP_FLAG_PERM_DEV_AUTH    0x00010000
#define TPM_CAP_FLAG_OPS_SPECIFIC     0x00020000
#define TPM_CAP_FLAG_CMD_AUDIT_SLOW   0x00040000
#define TPM_CAP_FLAG_CMD_AUDIT_FAST   0x00080000
#define TPM_CAP_FLAG_RESET_LOCK       0x00100000
#define TPM_CAP_FLAG_NV_COUNTERS      0x00200000
#define TPM_CAP_FLAG_NV_CLEAR         0x00400000
#define TPM_CAP_FLAG_PP_COMMANDS      0x00800000
#define TPM_CAP_FLAG_SELECT_PP        0x01000000
#define TPM_CAP_FLAG_PP             0x02000000
#define TPM_CAP_FLAG_PH               0x04000000
#define TPM_CAP_FLAG_ENABLE           0x08000000
#define TPM_CAP_FLAG_ACTIVE           0x10000000
#define TPM_CAP_FLAG_STARTUP          0x20000000
#define TPM_CAP_FLAG_CLEAR            0x40000000
#define TPM_CAP_FLAG_LOCK             0x80000000

// TPM Profile Structure
typedef struct _EAC_TPM_PROFILE {
    ULONG ManufacturerId;
    ULONG FirmwareVersion;
    ULONG SpecVersion;
    ULONG InterfaceType;
    ULONG InterfaceVersion;
    ULONG IsEnabled;
    ULONG IsActivated;
    ULONG IsOwned;
    WCHAR ManufacturerString[64];
    WCHAR FirmwareString[64];
    ULONG CapabilityFlags;
    TPM2_ST_NO_SESSIONS;
    TPM2_ST_SESSIONS;
    TPM2_CC_PCR_READ;
    TPM2_CC_PCR_EXTEND;
    TPM2_CC_HMAC_START;
    TPM2_CC_SEQUENCE_UPDATE;
    TPM2_CC_SEQUENCE_COMPLETE;
    TPM2_CC_SEQUENCE_ABORT;
    TPM2_CC_HMAC_FINISH;
    TPM2_CC_PCR_AUTH_UPDATE;
    TPM2_CC_PCR_SET_AUTH_POLICY;
    TPM2_CC_PCR_SET_AUTH_VALUE;
    TPM2_CC_PCR_LOCK;
    TPM2_CC_PCR_COUNTER_UPDATE;
    TPM2_CC_PCR_SET_TAGGED_PCR;
    TPM2_CC_PCR_SELECT_TAGGED_PCR;
    TPM2_RC_SUCCESS;
    TPM2_RC_HASH;
    TPM2_RC_HMAC;
    TPM2_RC_DISABLED;
    TPM2_RC_EXHAUSTED;
    TPM2_RC_AUTH_MISSING;
    TPM2_RC_POLICY;
    TPM2_RC_PCR;
    TPM2_RC_PCR_CHANGED;
    TPM2_RC_UPGRADE;
    TPM2_RC_TOO_MANY_CONTEXTS;
    TPM2_RC_AUTH_UNAVAILABLE;
    TPM2_RC_REBOOT;
    TPM2_RC_UNBALANCED;
    TPM2_RC_COMMAND_CODE;
    TPM2_RC_AUTHSIZE;
    TPM2_RC_AUTH_CONTEXT;
    TPM2_RC_NV_OFFSET;
    TPM2_RC_NV_AUTH;
    TPM2_RC_NV_SIZE;
    TPM2_RC_NV_SPACE;
    TPM2_RC_NV_PROTECTED;
    TPM2_RC_NV_INIT;
    TPM2_RC_NV_UNINITIALIZED;
    TPM2_RC_NV_SPACE_DEPLETED;
    TPM2_RC_NV_WRITE_LOCKED;
    TPM2_RC_NV_WRITE_PENDING;
    TPM2_RC_NV_CAPACITY;
    TPM2_RC_NV_RANGE;
} EAC_TPM_PROFILE, *PEAC_TPM_PROFILE;

// Function prototypes
NTSTATUS EacTpmInitialize(VOID);
NTSTATUS EacTpmRead(ULONG Offset, PULONG Value);
NTSTATUS EacTpmWrite(ULONG Offset, ULONG Value);
NTSTATUS EacTpmSpoof(PEAC_TPM_PROFILE Profile);
NTSTATUS EacTpmRestore(VOID);
NTSTATUS EacTpmReadPcr(ULONG PcrIndex, PULONG Value);
NTSTATUS EacTpmExtendPcr(ULONG PcrIndex, ULONG Value);
NTSTATUS EacTpmReadFirmwareVersion(PULONG Version);
NTSTATUS EacTpmSetFirmwareVersion(ULONG Version);

// TPM MMIO access
NTSTATUS EacTpmMmioRead(ULONG Offset, PULONG Value);
NTSTATUS EacTpmMmioWrite(ULONG Offset, ULONG Value);

// TPM command handling
NTSTATUS EacTpmProcessCommand(PVOID Command, ULONG CommandSize, PVOID Response, PULONG ResponseSize);

// TPM WMI support
NTSTATUS EacTpmWmiRead(ULONG InstanceId, PULONG Value);
NTSTATUS EacTpmWmiWrite(ULONG InstanceId, ULONG Value);

// TPM intercept hooks
typedef NTSTATUS(*EAC_TPM_READ_HOOK)(ULONG Offset, PULONG Value);
typedef NTSTATUS(*EAC_TPM_WRITE_HOOK)(ULONG Offset, ULONG Value);

extern EAC_TPM_READ_HOOK g_EacTpmReadHook;
extern EAC_TPM_WRITE_HOOK g_EacTpmWriteHook;

// TPM context
extern EAC_TPM_PROFILE g_EacTpmProfile;
