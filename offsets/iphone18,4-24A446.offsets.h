/* Terminus target profile: iPhone Air (iPhone18,4 / D23AP), iOS 27.0.1 (24A446)
 * Derived with OffsetFinder2 from the exact-build kernelcache.
 * STATIC DERIVATION ONLY - not validated on an iPhone Air.
 * Carrier plan follows the validated iPhone18,2 / 24A446 profile (A19 Pro, HWX subtype 10).
 */
{
    .identifier = "iphone18,4-24A446",
    .machine = "iPhone18,4",
    .build = "24A446",
    .capabilities = KRWCapabilityBootKCRead |
            KRWCapabilityBootKCWrite |
            KRWCapabilityUnalignedBufferIO |
            KRWCapabilityExactRelayRestore |
            KRWCapabilityTransientZeroWrite |
            KRWCapabilityArbitraryMappedRead |
            KRWCapabilityArbitraryMappedWrite |
            KRWCapabilityCrossQwordIO |
            KRWCapabilityCrossPageIO |
            KRWCapabilityNeighborPreserving |
            KRWCapabilityPersistentLifecycle,
    .staticKernelBase = 0xfffffe000700c000ULL,
    .imageSize = 0x4a18000ULL,
    .traceRingBase = 0xfffffe000b9dd6f0ULL,
    .traceRingCounter = 0xfffffe000b9f56f0ULL,
    .scratchBase = 0xfffffe000ba21000ULL,
    .scratchSize = 0x3000ULL,
    .textExecBase = 0xfffffe000aba4000ULL,
    .textExecProbeSize = 0x100000ULL,
    .hostVMInfo64ControlBase = 0xfffffe000b770128ULL,
    .hostVMInfo64DataBase = 0xfffffe000b871030ULL,
    .hostVMInfo64Size = 0x1a0,
    .bulkReadControlBase = 0xfffffe000b770218ULL,
    .bulkReadDataBase = 0xfffffe000b8712ccULL,
    .bulkReadFlavor = 3,
    .bulkReadCount = 4,
    .bulkReadAckControlBase = 0xfffffe000b770150ULL,
    .bulkReadAckDataBase = 0xfffffe000b8711d0ULL,
    .bulkReadAckFlavor = 5,
    .bulkReadAckCount = 12,
    .readPostObjectLinkOffset = 0x2710,
    .readSinkLowPlane = 237,
    .readSinkHighPlane = 238,
    .hwxCPUSubtype = 10,
    .readTemplate = "read_template",
    .readTemplateSize = 65536,
    .readTemplateSHA256 = "40105d616b233d7cc629b5ab58f213d419ae00c2840d3d5771ce337b08cb1e24",
    .writeTemplate = "write_max_template",
    .writeTemplateSize = 81920,
    .writeTemplateSHA256 = "e42142a4703dc6f575eda8ce3b3044a77a4b35b51b22a731455c3585d188e280",
    .writeLowPlane = 93,
    .writeHighPlane = 94,
    .exactBindVectorOffset = 0x160,
    .exactWriteTemplate = "write_exact6_template",
    .exactWriteTemplateSize = 81920,
    .exactWriteTemplateSHA256 = "8c176a4379c7c7ad30558ba5452c3f1f573f7b3bb430ddff48ae14a08cc8b636",
    .zeroTemplate = "zero_h18_template",
    .zeroTemplateSize = 81920,
    .zeroTemplateSHA256 = "c12e9328a4a7a0c16a402ad9a9706ba77c3a480853ebaab8f4db116c8747b83d",
    .zeroMapCount = 2,
},
