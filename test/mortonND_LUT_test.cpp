#include <morton-nd/mortonND_LUT.h>
#include "mortonND_LUT_test.h"
#include "mortonND_test_common.h"
#include "variadic_placeholder.h"

template<size_t FieldBits, typename Ret, typename ...Fields, size_t ...FieldIdx, size_t ...N>
bool TestEncodeMortonNDLutSet(type_sequence<Fields...>, std::index_sequence<FieldIdx...>, std::index_sequence<N...>) {
    // Generate all LUTs at compile-time
    static constexpr auto luts = std::make_tuple(mortonnd::MortonNDLutEncoder<sizeof...(Fields), FieldBits, (N + 1)>()...);

    // Create function wrappers for each LUT's Encode instance method
    static const auto funcs = std::make_tuple(std::function<Ret(Fields...)>(
        std::bind(
            static_cast<Ret(std::tuple_element<N, decltype(luts)>::type::*)(Fields...) const>(&std::tuple_element<N, decltype(luts)>::type::Encode),
            std::get<N>(luts),
            variadic_placeholder<FieldIdx>{}...
        )
    )...); // expands N, generating a function per LUT

    return Reduce(std::logical_and<bool>{},
        (std::cout << "  Test: Bits/Lookup = " << N + 1, TestEncodeFunction<FieldBits>(std::get<N>(funcs)))...
    );
}

template<size_t Fields, size_t Digits, size_t FieldBits = Digits / Fields>
bool TestEncodeMortonNDLutSet() {
    std::cout << "Testing " << Digits << "-bit " << Fields << "D LUT encoders (Bits/Field = " << FieldBits << ")..." << std::endl;

    // (LUT size doesn't affect the return type. 1 is arbitrary.)
    using T = typename mortonnd::MortonNDLutEncoder<Fields, FieldBits, 1>::type;
    return TestEncodeMortonNDLutSet<FieldBits, T>(
        make_type_sequence<Fields, T>(), std::make_index_sequence<Fields>{}, std::make_index_sequence<FieldBits>{});
}

bool mortonnd_lut::TestEncode() {
    return Reduce(
        std::logical_and<bool>{},

        // 1D
        TestEncodeMortonNDLutSet<1, 64, 18>(), // Limit FieldBits to 18
        TestEncodeMortonNDLutSet<1, 32, 18>(),
        TestEncodeMortonNDLutSet<1, 16>(),
        TestEncodeMortonNDLutSet<1, 8>(),

        // 2D
        TestEncodeMortonNDLutSet<2, 64, 18>(),
        TestEncodeMortonNDLutSet<2, 32>(),
        TestEncodeMortonNDLutSet<2, 16>(),
        TestEncodeMortonNDLutSet<2, 8>(),

        // 3D
        TestEncodeMortonNDLutSet<3, 64, 18>(),
        TestEncodeMortonNDLutSet<3, 32>(),
        TestEncodeMortonNDLutSet<3, 16>(),
        TestEncodeMortonNDLutSet<3, 8>(),

        // 4D
        TestEncodeMortonNDLutSet<4, 64>(),
        TestEncodeMortonNDLutSet<4, 32>(),
        TestEncodeMortonNDLutSet<4, 16>(),
        TestEncodeMortonNDLutSet<4, 8>(),

        // 5D
        TestEncodeMortonNDLutSet<5, 64>(),
        TestEncodeMortonNDLutSet<5, 32>(),
        TestEncodeMortonNDLutSet<5, 16>(),
        TestEncodeMortonNDLutSet<5, 8>(),

        // 8D
        TestEncodeMortonNDLutSet<8, 16>(),

        // 32 Dimensions
        TestEncodeMortonNDLutSet<32, 64>(),

        // 64 Dimensions
        TestEncodeMortonNDLutSet<64, 64>()
    );
}

template<size_t FieldBits, typename Ret, typename ...Fields, size_t ...FieldIdx, size_t ...N>
bool TestDecodeMortonNDLutSet(type_sequence<Fields...>, std::index_sequence<FieldIdx...>, std::index_sequence<N...>) {
    // Generate all LUTs at compile-time
    static constexpr auto luts = std::make_tuple(mortonnd::MortonNDLutDecoder<sizeof...(Fields), FieldBits, (N + 1)>()...);

    // Create function wrappers for each LUT's Encode instance method
    static const auto funcs = std::make_tuple(std::function<std::tuple<Fields...>(Ret)>(
        std::bind(
            static_cast<std::tuple<Fields...>(std::tuple_element<N, decltype(luts)>::type::*)(Ret) const>(&std::tuple_element<N, decltype(luts)>::type::Decode),
            std::get<N>(luts),
            std::placeholders::_1
        )
    )...); // expands N, generating a function per LUT

    return Reduce(std::logical_and<bool>{},
        (std::cout << "  Test: Bits/Lookup = " << (N + 1) << std::endl, TestDecodeFunction<FieldBits>(std::get<N>(funcs)))...
    );
}

template<size_t Fields, size_t Digits, size_t FieldBits = Digits / Fields>
bool TestDecodeMortonNDLutSet() {
    std::cout << "Testing " << Digits << "-bit " << Fields << "D LUT decoders (Bits/Field = " << FieldBits << ")..." << std::endl;

    // (LUT size doesn't affect the return type. 1 is arbitrary.)
    using T = typename mortonnd::MortonNDLutDecoder<Fields, FieldBits, 1>::type;
    return TestDecodeMortonNDLutSet<FieldBits, T>(
        make_type_sequence<Fields, T>(), std::make_index_sequence<Fields>{}, std::make_index_sequence<FieldBits>{});
}

bool mortonnd_lut::TestDecode() {
    return Reduce(
        std::logical_and<bool>{},

        // 1D
        TestDecodeMortonNDLutSet<1, 64, 18>(), // Limit FieldBits to 18
        TestDecodeMortonNDLutSet<1, 32, 18>(),
        TestDecodeMortonNDLutSet<1, 16>(),
        TestDecodeMortonNDLutSet<1, 8>(),

        // 2D
        TestDecodeMortonNDLutSet<2, 64, 18>(),
        TestDecodeMortonNDLutSet<2, 32>(),
        TestDecodeMortonNDLutSet<2, 16>(),
        TestDecodeMortonNDLutSet<2, 8>(),

        // 3D
        TestDecodeMortonNDLutSet<3, 64, 18>(),
        TestDecodeMortonNDLutSet<3, 32>(),
        TestDecodeMortonNDLutSet<3, 16>(),
        TestDecodeMortonNDLutSet<3, 8>(),

        // 4D
        TestDecodeMortonNDLutSet<4, 64>(),
        TestDecodeMortonNDLutSet<4, 32>(),
        TestDecodeMortonNDLutSet<4, 16>(),
        TestDecodeMortonNDLutSet<4, 8>(),

        // 5D
        TestDecodeMortonNDLutSet<5, 64>(),
        TestDecodeMortonNDLutSet<5, 32>(),
        TestDecodeMortonNDLutSet<5, 16>(),
        TestDecodeMortonNDLutSet<5, 8>(),

        // 8D
        TestDecodeMortonNDLutSet<8, 16>(),

        // 32 Dimensions
        TestDecodeMortonNDLutSet<32, 64>(),

        // 64 Dimensions
        TestDecodeMortonNDLutSet<64, 64>(),

        // Full-width 1D-4D default aliases, upper-bit boundaries, constexpr decode, and UDT fallback
        []() -> bool {
            struct CustomUInt {
                uint64_t v;
                constexpr CustomUInt(uint64_t x = 0) : v(x) {}
                constexpr operator std::size_t() const { return static_cast<std::size_t>(v); }
                constexpr CustomUInt operator>>(std::size_t s) const { return CustomUInt(v >> s); }
                constexpr CustomUInt operator<<(std::size_t s) const { return CustomUInt(v << s); }
                constexpr CustomUInt operator&(std::size_t m) const { return CustomUInt(v & m); }
                constexpr CustomUInt operator|(CustomUInt o) const { return CustomUInt(v | o.v); }
            };

            bool ok = true;
            constexpr auto dec_1d_64 = mortonnd::MortonNDLutDecoder<1, 64, 8>();
            constexpr auto dec_2d_32 = mortonnd::MortonNDLutDecoder_2D_32();
            constexpr auto dec_2d_64 = mortonnd::MortonNDLutDecoder_2D_64();
            constexpr auto dec_3d_32 = mortonnd::MortonNDLutDecoder_3D_32();
            constexpr auto dec_3d_64 = mortonnd::MortonNDLutDecoder_3D_64();
            constexpr auto dec_4d_32 = mortonnd::MortonNDLutDecoder<4, 8, 8>();
            constexpr auto dec_4d_64 = mortonnd::MortonNDLutDecoder<4, 16, 8>();
            constexpr auto dec_udt_3d = mortonnd::MortonNDLutDecoder<3, 10, 5, CustomUInt>();

            // Constexpr compile-time evaluation check (C++14)
            constexpr auto ct_3d_64 = dec_3d_64.Decode(0x4924924924924924ULL);
            static_assert(std::get<0>(ct_3d_64) == 0 && std::get<1>(ct_3d_64) == 0 && std::get<2>(ct_3d_64) == 0x1FFFFFULL,
                          "constexpr 3D 64-bit decode failed");
            constexpr auto ct_2d_64 = dec_2d_64.Decode(0xAAAAAAAAAAAAAAAAULL);
            static_assert(std::get<0>(ct_2d_64) == 0 && std::get<1>(ct_2d_64) == 0xFFFFFFFFULL,
                          "constexpr 2D 64-bit decode failed");
            constexpr auto ct_4d_64 = dec_4d_64.Decode(0x8888888888888888ULL);
            static_assert(std::get<0>(ct_4d_64) == 0 && std::get<3>(ct_4d_64) == 0xFFFFULL,
                          "constexpr 4D 64-bit decode failed");

            // 1D full 64-bit single-bit + all-ones
            for (std::size_t b = 0; b < 64; ++b) {
                const uint64_t code = uint64_t(1) << b;
                ok &= (std::get<0>(dec_1d_64.Decode(code)) == code);
            }
            ok &= (std::get<0>(dec_1d_64.Decode(~uint64_t(0))) == ~uint64_t(0));

            // 2D 32-bit and 64-bit: every bit position + alternating/all-ones masks
            for (std::size_t b = 0; b < 32; ++b) {
                const uint32_t code = uint32_t(1) << b;
                const auto got = dec_2d_32.Decode(code);
                ok &= (std::get<0>(got) == join_by_n<2>(code, 16));
                ok &= (std::get<1>(got) == join_by_n<2>(code >> 1, 16));
            }
            {
                const auto got = dec_2d_32.Decode(0xFFFFFFFFu);
                ok &= (std::get<0>(got) == 0xFFFFu && std::get<1>(got) == 0xFFFFu);
            }
            for (std::size_t b = 0; b < 64; ++b) {
                const uint64_t code = uint64_t(1) << b;
                const auto got = dec_2d_64.Decode(code);
                ok &= (std::get<0>(got) == join_by_n<2>(code, 32));
                ok &= (std::get<1>(got) == join_by_n<2>(code >> 1, 32));
            }
            {
                const auto got = dec_2d_64.Decode(0xFFFFFFFFFFFFFFFFULL);
                ok &= (std::get<0>(got) == 0xFFFFFFFFULL && std::get<1>(got) == 0xFFFFFFFFULL);
            }

            // 3D 32-bit (30-bit) and 64-bit (63-bit): every bit position + full masks
            for (std::size_t b = 0; b < 30; ++b) {
                const uint32_t code = uint32_t(1) << b;
                const auto got = dec_3d_32.Decode(code);
                ok &= (std::get<0>(got) == join_by_n<3>(code, 10));
                ok &= (std::get<1>(got) == join_by_n<3>(code >> 1, 10));
                ok &= (std::get<2>(got) == join_by_n<3>(code >> 2, 10));
            }
            {
                const auto got = dec_3d_32.Decode(0x3FFFFFFFu);
                ok &= (std::get<0>(got) == 0x3FFu && std::get<1>(got) == 0x3FFu && std::get<2>(got) == 0x3FFu);
            }
            for (std::size_t b = 0; b < 63; ++b) {
                const uint64_t code = uint64_t(1) << b;
                const auto got = dec_3d_64.Decode(code);
                ok &= (std::get<0>(got) == join_by_n<3>(code, 21));
                ok &= (std::get<1>(got) == join_by_n<3>(code >> 1, 21));
                ok &= (std::get<2>(got) == join_by_n<3>(code >> 2, 21));
            }
            {
                const auto got = dec_3d_64.Decode(0x7FFFFFFFFFFFFFFFULL);
                ok &= (std::get<0>(got) == 0x1FFFFFULL && std::get<1>(got) == 0x1FFFFFULL && std::get<2>(got) == 0x1FFFFFULL);
            }

            // 4D 32-bit and 64-bit: every bit position + full masks
            for (std::size_t b = 0; b < 32; ++b) {
                const uint32_t code = uint32_t(1) << b;
                const auto got = dec_4d_32.Decode(code);
                ok &= (std::get<0>(got) == join_by_n<4>(code, 8));
                ok &= (std::get<1>(got) == join_by_n<4>(code >> 1, 8));
                ok &= (std::get<2>(got) == join_by_n<4>(code >> 2, 8));
                ok &= (std::get<3>(got) == join_by_n<4>(code >> 3, 8));
            }
            {
                const auto got = dec_4d_32.Decode(0xFFFFFFFFu);
                ok &= (std::get<0>(got) == 0xFFu && std::get<1>(got) == 0xFFu && std::get<2>(got) == 0xFFu && std::get<3>(got) == 0xFFu);
            }
            for (std::size_t b = 0; b < 64; ++b) {
                const uint64_t code = uint64_t(1) << b;
                const auto got = dec_4d_64.Decode(code);
                ok &= (std::get<0>(got) == join_by_n<4>(code, 16));
                ok &= (std::get<1>(got) == join_by_n<4>(code >> 1, 16));
                ok &= (std::get<2>(got) == join_by_n<4>(code >> 2, 16));
                ok &= (std::get<3>(got) == join_by_n<4>(code >> 3, 16));
            }
            {
                const auto got = dec_4d_64.Decode(0xFFFFFFFFFFFFFFFFULL);
                ok &= (std::get<0>(got) == 0xFFFFULL && std::get<1>(got) == 0xFFFFULL && std::get<2>(got) == 0xFFFFULL && std::get<3>(got) == 0xFFFFULL);
            }

            // User-defined non-integral type uses general LUT path
            {
                const uint64_t sample = 0x2A55AA55ULL & 0x3FFFFFFFULL;
                const auto got = dec_udt_3d.Decode(CustomUInt(sample));
                ok &= (std::get<0>(got).v == join_by_n<3>(sample, 10));
                ok &= (std::get<1>(got).v == join_by_n<3>(sample >> 1, 10));
                ok &= (std::get<2>(got).v == join_by_n<3>(sample >> 2, 10));
            }

            return ok;
        }()
    );
}