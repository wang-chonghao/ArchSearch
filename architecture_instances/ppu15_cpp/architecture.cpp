#include "architecture.hpp"

namespace archsearch::generated::arch_5de8b0adcf19ba52dbcf {
using namespace archsearch::native;
namespace {
constexpr std::array<Capability, 6> cap_0 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_1 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_2 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_3 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_4 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_5 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_6 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_7 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_8 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_9 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_10 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_11 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_12 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_13 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_14 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_15 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_16 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_17 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_18 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_19 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_20 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_21 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_22 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_23 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_24 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_25 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_26 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_27 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_28 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_29 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_30 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_31 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_32 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_33 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_34 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_35 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_36 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_37 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_38 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_39 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_40 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_41 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_42 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_43 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_44 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_45 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_46 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_47 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_48 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_49 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_50 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_51 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_52 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_53 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_54 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_55 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_56 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_57 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_58 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_59 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_60 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_61 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_62 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_63 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_64 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_65 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_66 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_67 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_68 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_69 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_70 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_71 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_72 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_73 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_74 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_75 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_76 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_77 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_78 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_79 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_80 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_81 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_82 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_83 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_84 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_85 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_86 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_87 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_88 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_89 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_90 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_91 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_92 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_93 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_94 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_95 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_96 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_97 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_98 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_99 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_100 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_101 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_102 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_103 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_104 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_105 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_106 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_107 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_108 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_109 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_110 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_111 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_112 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_113 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_114 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_115 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_116 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_117 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_118 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_119 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_120 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_121 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_122 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_123 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_124 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_125 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_126 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_127 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_128 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_129 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_130 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_131 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_132 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_133 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_134 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_135 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_136 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_137 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_138 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_139 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_140 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_141 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_142 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_143 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_144 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_145 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_146 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_147 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_148 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_149 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_150 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_151 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 6> cap_152 = {{
    {std::string_view("matmul.float32.float32", 22), 5324800000000.0, Unit::Flops},
    {std::string_view("matmul.float16.float32", 22), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.bfloat16.float32", 23), 10649600000000.0, Unit::Flops},
    {std::string_view("matmul.float8_e4m3.float32", 26), 21299200000000.0, Unit::Flops},
    {std::string_view("matmul.float4_e2m1fn.float32", 28), 42598400000000.0, Unit::Flops},
    {std::string_view("matmul.custom[tfloat32].float32", 31), 5324800000000.0, Unit::Flops},
}};
constexpr std::array<Capability, 21> cap_153 = {{
    {std::string_view("add.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("sub.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("mul.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("fma.float16", 11), 332800000000.0, Unit::ElementOps},
    {std::string_view("add.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.float32", 11), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("sub.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("mul.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("fma.float64", 11), 41600000000.0, Unit::ElementOps},
    {std::string_view("add.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("fma.bfloat16", 12), 166400000000.0, Unit::ElementOps},
    {std::string_view("add.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("sub.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("mul.custom[tfloat32]", 20), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.bfloat16.custom[tfloat32]", 30), 166400000000.0, Unit::ElementOps},
    {std::string_view("cast.custom[tfloat32].float32", 29), 166400000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 8> cap_154 = {{
    {std::string_view("exp.float16", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp.float32", 11), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float16", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("exp2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float32", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("rsqrt.float16", 13), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float32", 12), 20800000000.0, Unit::ElementOps},
    {std::string_view("log2.float16", 12), 20800000000.0, Unit::ElementOps},
}};
constexpr std::array<Capability, 1> cap_155 = {{
    {std::string_view("shuffle_xor.float32", 19), 41600000000.0, Unit::ElementOps},
}};
constexpr std::array<Compute, 156> computes = {{
    {5, view(cap_0)},
    {6, view(cap_1)},
    {7, view(cap_2)},
    {8, view(cap_3)},
    {16, view(cap_4)},
    {17, view(cap_5)},
    {18, view(cap_6)},
    {19, view(cap_7)},
    {27, view(cap_8)},
    {28, view(cap_9)},
    {29, view(cap_10)},
    {30, view(cap_11)},
    {38, view(cap_12)},
    {39, view(cap_13)},
    {40, view(cap_14)},
    {41, view(cap_15)},
    {52, view(cap_16)},
    {53, view(cap_17)},
    {54, view(cap_18)},
    {55, view(cap_19)},
    {63, view(cap_20)},
    {64, view(cap_21)},
    {65, view(cap_22)},
    {66, view(cap_23)},
    {74, view(cap_24)},
    {75, view(cap_25)},
    {76, view(cap_26)},
    {77, view(cap_27)},
    {85, view(cap_28)},
    {86, view(cap_29)},
    {87, view(cap_30)},
    {88, view(cap_31)},
    {99, view(cap_32)},
    {100, view(cap_33)},
    {101, view(cap_34)},
    {102, view(cap_35)},
    {110, view(cap_36)},
    {111, view(cap_37)},
    {112, view(cap_38)},
    {113, view(cap_39)},
    {121, view(cap_40)},
    {122, view(cap_41)},
    {123, view(cap_42)},
    {124, view(cap_43)},
    {132, view(cap_44)},
    {133, view(cap_45)},
    {134, view(cap_46)},
    {135, view(cap_47)},
    {146, view(cap_48)},
    {147, view(cap_49)},
    {148, view(cap_50)},
    {149, view(cap_51)},
    {157, view(cap_52)},
    {158, view(cap_53)},
    {159, view(cap_54)},
    {160, view(cap_55)},
    {168, view(cap_56)},
    {169, view(cap_57)},
    {170, view(cap_58)},
    {171, view(cap_59)},
    {179, view(cap_60)},
    {180, view(cap_61)},
    {181, view(cap_62)},
    {182, view(cap_63)},
    {193, view(cap_64)},
    {194, view(cap_65)},
    {195, view(cap_66)},
    {196, view(cap_67)},
    {204, view(cap_68)},
    {205, view(cap_69)},
    {206, view(cap_70)},
    {207, view(cap_71)},
    {215, view(cap_72)},
    {216, view(cap_73)},
    {217, view(cap_74)},
    {218, view(cap_75)},
    {226, view(cap_76)},
    {227, view(cap_77)},
    {228, view(cap_78)},
    {229, view(cap_79)},
    {240, view(cap_80)},
    {241, view(cap_81)},
    {242, view(cap_82)},
    {243, view(cap_83)},
    {251, view(cap_84)},
    {252, view(cap_85)},
    {253, view(cap_86)},
    {254, view(cap_87)},
    {262, view(cap_88)},
    {263, view(cap_89)},
    {264, view(cap_90)},
    {265, view(cap_91)},
    {273, view(cap_92)},
    {274, view(cap_93)},
    {275, view(cap_94)},
    {276, view(cap_95)},
    {287, view(cap_96)},
    {288, view(cap_97)},
    {289, view(cap_98)},
    {290, view(cap_99)},
    {298, view(cap_100)},
    {299, view(cap_101)},
    {300, view(cap_102)},
    {301, view(cap_103)},
    {309, view(cap_104)},
    {310, view(cap_105)},
    {311, view(cap_106)},
    {312, view(cap_107)},
    {320, view(cap_108)},
    {321, view(cap_109)},
    {322, view(cap_110)},
    {323, view(cap_111)},
    {334, view(cap_112)},
    {335, view(cap_113)},
    {336, view(cap_114)},
    {337, view(cap_115)},
    {345, view(cap_116)},
    {346, view(cap_117)},
    {347, view(cap_118)},
    {348, view(cap_119)},
    {356, view(cap_120)},
    {357, view(cap_121)},
    {358, view(cap_122)},
    {359, view(cap_123)},
    {367, view(cap_124)},
    {368, view(cap_125)},
    {369, view(cap_126)},
    {370, view(cap_127)},
    {381, view(cap_128)},
    {382, view(cap_129)},
    {383, view(cap_130)},
    {384, view(cap_131)},
    {392, view(cap_132)},
    {393, view(cap_133)},
    {394, view(cap_134)},
    {395, view(cap_135)},
    {403, view(cap_136)},
    {404, view(cap_137)},
    {405, view(cap_138)},
    {406, view(cap_139)},
    {414, view(cap_140)},
    {415, view(cap_141)},
    {416, view(cap_142)},
    {417, view(cap_143)},
    {428, view(cap_144)},
    {429, view(cap_145)},
    {430, view(cap_146)},
    {431, view(cap_147)},
    {439, view(cap_148)},
    {440, view(cap_149)},
    {441, view(cap_150)},
    {442, view(cap_151)},
    {450, view(cap_152)},
    {451, view(cap_153)},
    {452, view(cap_154)},
    {453, view(cap_155)},
}};
constexpr std::array<Storage, 129> storages = {{
    {std::string_view("hbm", 3), 0, StorageKind::Memory, 154618822656ULL, {3200000000000.0, 3200000000000.0, true, 3200000000000.0}, 2.3076923076923078e-07, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("llc", 3), 1, StorageKind::Cache, 33554432ULL, {2662400000000.0, 2662400000000.0, true, 2662400000000.0}, 7.692307692307692e-08, Policy::WritebackHit, Policy::AllocateMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce0.l2", 6), 4, StorageKind::Cache, 1572864ULL, {1331200000000.0, 332800000000.0, true, 1331200000000.0}, 2.3076923076923076e-08, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce0.cu0.tsm", 11), 9, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce0.cu0.kvd", 11), 10, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce0.cu0.register", 16), 11, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce0.cu1.tsm", 11), 20, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce0.cu1.kvd", 11), 21, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce0.cu1.register", 16), 22, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce0.cu2.tsm", 11), 31, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce0.cu2.kvd", 11), 32, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce0.cu2.register", 16), 33, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce0.cu3.tsm", 11), 42, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce0.cu3.kvd", 11), 43, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce0.cu3.register", 16), 44, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce1.l2", 6), 51, StorageKind::Cache, 1572864ULL, {1331200000000.0, 332800000000.0, true, 1331200000000.0}, 2.3076923076923076e-08, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce1.cu0.tsm", 11), 56, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce1.cu0.kvd", 11), 57, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce1.cu0.register", 16), 58, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce1.cu1.tsm", 11), 67, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce1.cu1.kvd", 11), 68, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce1.cu1.register", 16), 69, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce1.cu2.tsm", 11), 78, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce1.cu2.kvd", 11), 79, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce1.cu2.register", 16), 80, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce1.cu3.tsm", 11), 89, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce1.cu3.kvd", 11), 90, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce1.cu3.register", 16), 91, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce2.l2", 6), 98, StorageKind::Cache, 1572864ULL, {1331200000000.0, 332800000000.0, true, 1331200000000.0}, 2.3076923076923076e-08, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce2.cu0.tsm", 11), 103, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce2.cu0.kvd", 11), 104, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce2.cu0.register", 16), 105, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce2.cu1.tsm", 11), 114, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce2.cu1.kvd", 11), 115, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce2.cu1.register", 16), 116, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce2.cu2.tsm", 11), 125, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce2.cu2.kvd", 11), 126, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce2.cu2.register", 16), 127, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce2.cu3.tsm", 11), 136, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce2.cu3.kvd", 11), 137, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce2.cu3.register", 16), 138, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce3.l2", 6), 145, StorageKind::Cache, 1572864ULL, {1331200000000.0, 332800000000.0, true, 1331200000000.0}, 2.3076923076923076e-08, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce3.cu0.tsm", 11), 150, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce3.cu0.kvd", 11), 151, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce3.cu0.register", 16), 152, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce3.cu1.tsm", 11), 161, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce3.cu1.kvd", 11), 162, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce3.cu1.register", 16), 163, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce3.cu2.tsm", 11), 172, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce3.cu2.kvd", 11), 173, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce3.cu2.register", 16), 174, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce3.cu3.tsm", 11), 183, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce3.cu3.kvd", 11), 184, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce3.cu3.register", 16), 185, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce4.l2", 6), 192, StorageKind::Cache, 1572864ULL, {1331200000000.0, 332800000000.0, true, 1331200000000.0}, 2.3076923076923076e-08, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce4.cu0.tsm", 11), 197, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce4.cu0.kvd", 11), 198, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce4.cu0.register", 16), 199, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce4.cu1.tsm", 11), 208, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce4.cu1.kvd", 11), 209, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce4.cu1.register", 16), 210, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce4.cu2.tsm", 11), 219, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce4.cu2.kvd", 11), 220, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce4.cu2.register", 16), 221, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce4.cu3.tsm", 11), 230, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce4.cu3.kvd", 11), 231, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce4.cu3.register", 16), 232, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce5.l2", 6), 239, StorageKind::Cache, 1572864ULL, {1331200000000.0, 332800000000.0, true, 1331200000000.0}, 2.3076923076923076e-08, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce5.cu0.tsm", 11), 244, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce5.cu0.kvd", 11), 245, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce5.cu0.register", 16), 246, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce5.cu1.tsm", 11), 255, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce5.cu1.kvd", 11), 256, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce5.cu1.register", 16), 257, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce5.cu2.tsm", 11), 266, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce5.cu2.kvd", 11), 267, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce5.cu2.register", 16), 268, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce5.cu3.tsm", 11), 277, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce5.cu3.kvd", 11), 278, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce5.cu3.register", 16), 279, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce6.l2", 6), 286, StorageKind::Cache, 1572864ULL, {1331200000000.0, 332800000000.0, true, 1331200000000.0}, 2.3076923076923076e-08, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce6.cu0.tsm", 11), 291, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce6.cu0.kvd", 11), 292, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce6.cu0.register", 16), 293, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce6.cu1.tsm", 11), 302, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce6.cu1.kvd", 11), 303, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce6.cu1.register", 16), 304, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce6.cu2.tsm", 11), 313, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce6.cu2.kvd", 11), 314, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce6.cu2.register", 16), 315, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce6.cu3.tsm", 11), 324, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce6.cu3.kvd", 11), 325, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce6.cu3.register", 16), 326, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce7.l2", 6), 333, StorageKind::Cache, 1572864ULL, {1331200000000.0, 332800000000.0, true, 1331200000000.0}, 2.3076923076923076e-08, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce7.cu0.tsm", 11), 338, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce7.cu0.kvd", 11), 339, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce7.cu0.register", 16), 340, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce7.cu1.tsm", 11), 349, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce7.cu1.kvd", 11), 350, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce7.cu1.register", 16), 351, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce7.cu2.tsm", 11), 360, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce7.cu2.kvd", 11), 361, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce7.cu2.register", 16), 362, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce7.cu3.tsm", 11), 371, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce7.cu3.kvd", 11), 372, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce7.cu3.register", 16), 373, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce8.l2", 6), 380, StorageKind::Cache, 1572864ULL, {1331200000000.0, 332800000000.0, true, 1331200000000.0}, 2.3076923076923076e-08, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce8.cu0.tsm", 11), 385, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce8.cu0.kvd", 11), 386, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce8.cu0.register", 16), 387, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce8.cu1.tsm", 11), 396, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce8.cu1.kvd", 11), 397, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce8.cu1.register", 16), 398, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce8.cu2.tsm", 11), 407, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce8.cu2.kvd", 11), 408, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce8.cu2.register", 16), 409, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce8.cu3.tsm", 11), 418, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce8.cu3.kvd", 11), 419, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce8.cu3.register", 16), 420, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce9.l2", 6), 427, StorageKind::Cache, 1572864ULL, {1331200000000.0, 332800000000.0, true, 1331200000000.0}, 2.3076923076923076e-08, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce9.cu0.tsm", 11), 432, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce9.cu0.kvd", 11), 433, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce9.cu0.register", 16), 434, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce9.cu1.tsm", 11), 443, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce9.cu1.kvd", 11), 444, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce9.cu1.register", 16), 445, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
    {std::string_view("ce9.cu2.tsm", 11), 454, StorageKind::Buffer, 262144ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 2.3076923076923076e-08, Policy::None, Policy::None, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce9.cu2.kvd", 11), 455, StorageKind::Cache, 65536ULL, {166400000000.0, 166400000000.0, true, 166400000000.0}, 6.153846153846154e-09, Policy::WritethroughHit, Policy::WritethroughMiss, none, true, true, {false, 0ULL}, {false, 0ULL}},
    {std::string_view("ce9.cu2.register", 16), 456, StorageKind::Register, 524288ULL, {0.0, 0.0, false, 0.0}, 0.0, Policy::None, Policy::None, none, false, false, {true, 4ULL}, {false, 0ULL}},
}};
constexpr std::array<Hybrid, 0> hybrids = {{
}};
constexpr std::array<Link, 178> links = {{
    {2, 0, 1, 0, 1, {3200000000000.0, 0.0, true, 3200000000000.0}, 0.0},
    {3, 1, 0, 1, 0, {0.0, 3200000000000.0, true, 3200000000000.0}, 0.0},
    {12, 2, 3, 6, 15, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {13, 3, 2, 15, 6, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {14, 2, 4, 6, 16, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {15, 4, 2, 16, 6, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {23, 2, 6, 6, 34, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {24, 6, 2, 34, 6, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {25, 2, 7, 6, 35, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {26, 7, 2, 35, 6, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {34, 2, 9, 6, 53, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {35, 9, 2, 53, 6, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {36, 2, 10, 6, 54, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {37, 10, 2, 54, 6, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {45, 2, 12, 6, 72, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {46, 12, 2, 72, 6, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {47, 2, 13, 6, 73, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {48, 13, 2, 73, 6, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {49, 1, 2, 1, 6, {332800000000.0, 0.0, true, 332800000000.0}, 0.0},
    {50, 2, 1, 6, 1, {0.0, 2662400000000.0, true, 2662400000000.0}, 0.0},
    {59, 15, 16, 87, 96, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {60, 16, 15, 96, 87, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {61, 15, 17, 87, 97, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {62, 17, 15, 97, 87, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {70, 15, 19, 87, 115, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {71, 19, 15, 115, 87, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {72, 15, 20, 87, 116, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {73, 20, 15, 116, 87, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {81, 15, 22, 87, 134, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {82, 22, 15, 134, 87, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {83, 15, 23, 87, 135, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {84, 23, 15, 135, 87, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {92, 15, 25, 87, 153, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {93, 25, 15, 153, 87, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {94, 15, 26, 87, 154, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {95, 26, 15, 154, 87, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {96, 1, 15, 1, 87, {332800000000.0, 0.0, true, 332800000000.0}, 0.0},
    {97, 15, 1, 87, 1, {0.0, 2662400000000.0, true, 2662400000000.0}, 0.0},
    {106, 28, 29, 168, 177, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {107, 29, 28, 177, 168, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {108, 28, 30, 168, 178, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {109, 30, 28, 178, 168, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {117, 28, 32, 168, 196, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {118, 32, 28, 196, 168, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {119, 28, 33, 168, 197, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {120, 33, 28, 197, 168, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {128, 28, 35, 168, 215, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {129, 35, 28, 215, 168, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {130, 28, 36, 168, 216, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {131, 36, 28, 216, 168, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {139, 28, 38, 168, 234, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {140, 38, 28, 234, 168, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {141, 28, 39, 168, 235, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {142, 39, 28, 235, 168, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {143, 1, 28, 1, 168, {332800000000.0, 0.0, true, 332800000000.0}, 0.0},
    {144, 28, 1, 168, 1, {0.0, 2662400000000.0, true, 2662400000000.0}, 0.0},
    {153, 41, 42, 249, 258, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {154, 42, 41, 258, 249, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {155, 41, 43, 249, 259, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {156, 43, 41, 259, 249, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {164, 41, 45, 249, 277, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {165, 45, 41, 277, 249, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {166, 41, 46, 249, 278, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {167, 46, 41, 278, 249, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {175, 41, 48, 249, 296, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {176, 48, 41, 296, 249, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {177, 41, 49, 249, 297, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {178, 49, 41, 297, 249, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {186, 41, 51, 249, 315, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {187, 51, 41, 315, 249, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {188, 41, 52, 249, 316, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {189, 52, 41, 316, 249, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {190, 1, 41, 1, 249, {332800000000.0, 0.0, true, 332800000000.0}, 0.0},
    {191, 41, 1, 249, 1, {0.0, 2662400000000.0, true, 2662400000000.0}, 0.0},
    {200, 54, 55, 330, 339, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {201, 55, 54, 339, 330, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {202, 54, 56, 330, 340, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {203, 56, 54, 340, 330, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {211, 54, 58, 330, 358, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {212, 58, 54, 358, 330, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {213, 54, 59, 330, 359, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {214, 59, 54, 359, 330, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {222, 54, 61, 330, 377, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {223, 61, 54, 377, 330, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {224, 54, 62, 330, 378, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {225, 62, 54, 378, 330, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {233, 54, 64, 330, 396, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {234, 64, 54, 396, 330, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {235, 54, 65, 330, 397, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {236, 65, 54, 397, 330, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {237, 1, 54, 1, 330, {332800000000.0, 0.0, true, 332800000000.0}, 0.0},
    {238, 54, 1, 330, 1, {0.0, 2662400000000.0, true, 2662400000000.0}, 0.0},
    {247, 67, 68, 411, 420, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {248, 68, 67, 420, 411, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {249, 67, 69, 411, 421, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {250, 69, 67, 421, 411, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {258, 67, 71, 411, 439, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {259, 71, 67, 439, 411, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {260, 67, 72, 411, 440, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {261, 72, 67, 440, 411, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {269, 67, 74, 411, 458, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {270, 74, 67, 458, 411, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {271, 67, 75, 411, 459, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {272, 75, 67, 459, 411, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {280, 67, 77, 411, 477, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {281, 77, 67, 477, 411, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {282, 67, 78, 411, 478, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {283, 78, 67, 478, 411, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {284, 1, 67, 1, 411, {332800000000.0, 0.0, true, 332800000000.0}, 0.0},
    {285, 67, 1, 411, 1, {0.0, 2662400000000.0, true, 2662400000000.0}, 0.0},
    {294, 80, 81, 492, 501, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {295, 81, 80, 501, 492, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {296, 80, 82, 492, 502, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {297, 82, 80, 502, 492, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {305, 80, 84, 492, 520, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {306, 84, 80, 520, 492, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {307, 80, 85, 492, 521, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {308, 85, 80, 521, 492, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {316, 80, 87, 492, 539, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {317, 87, 80, 539, 492, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {318, 80, 88, 492, 540, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {319, 88, 80, 540, 492, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {327, 80, 90, 492, 558, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {328, 90, 80, 558, 492, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {329, 80, 91, 492, 559, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {330, 91, 80, 559, 492, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {331, 1, 80, 1, 492, {332800000000.0, 0.0, true, 332800000000.0}, 0.0},
    {332, 80, 1, 492, 1, {0.0, 2662400000000.0, true, 2662400000000.0}, 0.0},
    {341, 93, 94, 573, 582, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {342, 94, 93, 582, 573, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {343, 93, 95, 573, 583, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {344, 95, 93, 583, 573, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {352, 93, 97, 573, 601, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {353, 97, 93, 601, 573, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {354, 93, 98, 573, 602, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {355, 98, 93, 602, 573, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {363, 93, 100, 573, 620, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {364, 100, 93, 620, 573, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {365, 93, 101, 573, 621, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {366, 101, 93, 621, 573, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {374, 93, 103, 573, 639, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {375, 103, 93, 639, 573, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {376, 93, 104, 573, 640, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {377, 104, 93, 640, 573, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {378, 1, 93, 1, 573, {332800000000.0, 0.0, true, 332800000000.0}, 0.0},
    {379, 93, 1, 573, 1, {0.0, 2662400000000.0, true, 2662400000000.0}, 0.0},
    {388, 106, 107, 654, 663, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {389, 107, 106, 663, 654, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {390, 106, 108, 654, 664, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {391, 108, 106, 664, 654, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {399, 106, 110, 654, 682, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {400, 110, 106, 682, 654, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {401, 106, 111, 654, 683, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {402, 111, 106, 683, 654, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {410, 106, 113, 654, 701, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {411, 113, 106, 701, 654, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {412, 106, 114, 654, 702, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {413, 114, 106, 702, 654, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {421, 106, 116, 654, 720, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {422, 116, 106, 720, 654, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {423, 106, 117, 654, 721, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {424, 117, 106, 721, 654, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {425, 1, 106, 1, 654, {332800000000.0, 0.0, true, 332800000000.0}, 0.0},
    {426, 106, 1, 654, 1, {0.0, 2662400000000.0, true, 2662400000000.0}, 0.0},
    {435, 119, 120, 735, 744, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {436, 120, 119, 744, 735, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {437, 119, 121, 735, 745, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {438, 121, 119, 745, 735, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {446, 119, 123, 735, 763, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {447, 123, 119, 763, 735, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {448, 119, 124, 735, 764, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {449, 124, 119, 764, 735, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {457, 119, 126, 735, 782, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {458, 126, 119, 782, 735, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {459, 119, 127, 735, 783, {1331200000000.0, 0.0, true, 1331200000000.0}, 0.0},
    {460, 127, 119, 783, 735, {0.0, 332800000000.0, true, 332800000000.0}, 0.0},
    {461, 1, 119, 1, 735, {332800000000.0, 0.0, true, 332800000000.0}, 0.0},
    {462, 119, 1, 735, 1, {0.0, 2662400000000.0, true, 2662400000000.0}, 0.0},
}};
constexpr std::array<Component, 463> components = {{
    {std::string_view("hbm", 3), ComponentKind::Storage, 0},
    {std::string_view("llc", 3), ComponentKind::Storage, 1},
    {std::string_view("hbm_to_llc", 10), ComponentKind::Link, 0},
    {std::string_view("llc_to_hbm", 10), ComponentKind::Link, 1},
    {std::string_view("ce0.l2", 6), ComponentKind::Storage, 2},
    {std::string_view("ce0.cu0.cube", 12), ComponentKind::Compute, 0},
    {std::string_view("ce0.cu0.simd", 12), ComponentKind::Compute, 1},
    {std::string_view("ce0.cu0.sfu", 11), ComponentKind::Compute, 2},
    {std::string_view("ce0.cu0.shfl", 12), ComponentKind::Compute, 3},
    {std::string_view("ce0.cu0.tsm", 11), ComponentKind::Storage, 3},
    {std::string_view("ce0.cu0.kvd", 11), ComponentKind::Storage, 4},
    {std::string_view("ce0.cu0.register", 16), ComponentKind::Register, 5},
    {std::string_view("ce0.to_cu0_tsm", 14), ComponentKind::Link, 2},
    {std::string_view("ce0.from_cu0_tsm", 16), ComponentKind::Link, 3},
    {std::string_view("ce0.to_cu0_kvd", 14), ComponentKind::Link, 4},
    {std::string_view("ce0.from_cu0_kvd", 16), ComponentKind::Link, 5},
    {std::string_view("ce0.cu1.cube", 12), ComponentKind::Compute, 4},
    {std::string_view("ce0.cu1.simd", 12), ComponentKind::Compute, 5},
    {std::string_view("ce0.cu1.sfu", 11), ComponentKind::Compute, 6},
    {std::string_view("ce0.cu1.shfl", 12), ComponentKind::Compute, 7},
    {std::string_view("ce0.cu1.tsm", 11), ComponentKind::Storage, 6},
    {std::string_view("ce0.cu1.kvd", 11), ComponentKind::Storage, 7},
    {std::string_view("ce0.cu1.register", 16), ComponentKind::Register, 8},
    {std::string_view("ce0.to_cu1_tsm", 14), ComponentKind::Link, 6},
    {std::string_view("ce0.from_cu1_tsm", 16), ComponentKind::Link, 7},
    {std::string_view("ce0.to_cu1_kvd", 14), ComponentKind::Link, 8},
    {std::string_view("ce0.from_cu1_kvd", 16), ComponentKind::Link, 9},
    {std::string_view("ce0.cu2.cube", 12), ComponentKind::Compute, 8},
    {std::string_view("ce0.cu2.simd", 12), ComponentKind::Compute, 9},
    {std::string_view("ce0.cu2.sfu", 11), ComponentKind::Compute, 10},
    {std::string_view("ce0.cu2.shfl", 12), ComponentKind::Compute, 11},
    {std::string_view("ce0.cu2.tsm", 11), ComponentKind::Storage, 9},
    {std::string_view("ce0.cu2.kvd", 11), ComponentKind::Storage, 10},
    {std::string_view("ce0.cu2.register", 16), ComponentKind::Register, 11},
    {std::string_view("ce0.to_cu2_tsm", 14), ComponentKind::Link, 10},
    {std::string_view("ce0.from_cu2_tsm", 16), ComponentKind::Link, 11},
    {std::string_view("ce0.to_cu2_kvd", 14), ComponentKind::Link, 12},
    {std::string_view("ce0.from_cu2_kvd", 16), ComponentKind::Link, 13},
    {std::string_view("ce0.cu3.cube", 12), ComponentKind::Compute, 12},
    {std::string_view("ce0.cu3.simd", 12), ComponentKind::Compute, 13},
    {std::string_view("ce0.cu3.sfu", 11), ComponentKind::Compute, 14},
    {std::string_view("ce0.cu3.shfl", 12), ComponentKind::Compute, 15},
    {std::string_view("ce0.cu3.tsm", 11), ComponentKind::Storage, 12},
    {std::string_view("ce0.cu3.kvd", 11), ComponentKind::Storage, 13},
    {std::string_view("ce0.cu3.register", 16), ComponentKind::Register, 14},
    {std::string_view("ce0.to_cu3_tsm", 14), ComponentKind::Link, 14},
    {std::string_view("ce0.from_cu3_tsm", 16), ComponentKind::Link, 15},
    {std::string_view("ce0.to_cu3_kvd", 14), ComponentKind::Link, 16},
    {std::string_view("ce0.from_cu3_kvd", 16), ComponentKind::Link, 17},
    {std::string_view("to_ce0", 6), ComponentKind::Link, 18},
    {std::string_view("from_ce0", 8), ComponentKind::Link, 19},
    {std::string_view("ce1.l2", 6), ComponentKind::Storage, 15},
    {std::string_view("ce1.cu0.cube", 12), ComponentKind::Compute, 16},
    {std::string_view("ce1.cu0.simd", 12), ComponentKind::Compute, 17},
    {std::string_view("ce1.cu0.sfu", 11), ComponentKind::Compute, 18},
    {std::string_view("ce1.cu0.shfl", 12), ComponentKind::Compute, 19},
    {std::string_view("ce1.cu0.tsm", 11), ComponentKind::Storage, 16},
    {std::string_view("ce1.cu0.kvd", 11), ComponentKind::Storage, 17},
    {std::string_view("ce1.cu0.register", 16), ComponentKind::Register, 18},
    {std::string_view("ce1.to_cu0_tsm", 14), ComponentKind::Link, 20},
    {std::string_view("ce1.from_cu0_tsm", 16), ComponentKind::Link, 21},
    {std::string_view("ce1.to_cu0_kvd", 14), ComponentKind::Link, 22},
    {std::string_view("ce1.from_cu0_kvd", 16), ComponentKind::Link, 23},
    {std::string_view("ce1.cu1.cube", 12), ComponentKind::Compute, 20},
    {std::string_view("ce1.cu1.simd", 12), ComponentKind::Compute, 21},
    {std::string_view("ce1.cu1.sfu", 11), ComponentKind::Compute, 22},
    {std::string_view("ce1.cu1.shfl", 12), ComponentKind::Compute, 23},
    {std::string_view("ce1.cu1.tsm", 11), ComponentKind::Storage, 19},
    {std::string_view("ce1.cu1.kvd", 11), ComponentKind::Storage, 20},
    {std::string_view("ce1.cu1.register", 16), ComponentKind::Register, 21},
    {std::string_view("ce1.to_cu1_tsm", 14), ComponentKind::Link, 24},
    {std::string_view("ce1.from_cu1_tsm", 16), ComponentKind::Link, 25},
    {std::string_view("ce1.to_cu1_kvd", 14), ComponentKind::Link, 26},
    {std::string_view("ce1.from_cu1_kvd", 16), ComponentKind::Link, 27},
    {std::string_view("ce1.cu2.cube", 12), ComponentKind::Compute, 24},
    {std::string_view("ce1.cu2.simd", 12), ComponentKind::Compute, 25},
    {std::string_view("ce1.cu2.sfu", 11), ComponentKind::Compute, 26},
    {std::string_view("ce1.cu2.shfl", 12), ComponentKind::Compute, 27},
    {std::string_view("ce1.cu2.tsm", 11), ComponentKind::Storage, 22},
    {std::string_view("ce1.cu2.kvd", 11), ComponentKind::Storage, 23},
    {std::string_view("ce1.cu2.register", 16), ComponentKind::Register, 24},
    {std::string_view("ce1.to_cu2_tsm", 14), ComponentKind::Link, 28},
    {std::string_view("ce1.from_cu2_tsm", 16), ComponentKind::Link, 29},
    {std::string_view("ce1.to_cu2_kvd", 14), ComponentKind::Link, 30},
    {std::string_view("ce1.from_cu2_kvd", 16), ComponentKind::Link, 31},
    {std::string_view("ce1.cu3.cube", 12), ComponentKind::Compute, 28},
    {std::string_view("ce1.cu3.simd", 12), ComponentKind::Compute, 29},
    {std::string_view("ce1.cu3.sfu", 11), ComponentKind::Compute, 30},
    {std::string_view("ce1.cu3.shfl", 12), ComponentKind::Compute, 31},
    {std::string_view("ce1.cu3.tsm", 11), ComponentKind::Storage, 25},
    {std::string_view("ce1.cu3.kvd", 11), ComponentKind::Storage, 26},
    {std::string_view("ce1.cu3.register", 16), ComponentKind::Register, 27},
    {std::string_view("ce1.to_cu3_tsm", 14), ComponentKind::Link, 32},
    {std::string_view("ce1.from_cu3_tsm", 16), ComponentKind::Link, 33},
    {std::string_view("ce1.to_cu3_kvd", 14), ComponentKind::Link, 34},
    {std::string_view("ce1.from_cu3_kvd", 16), ComponentKind::Link, 35},
    {std::string_view("to_ce1", 6), ComponentKind::Link, 36},
    {std::string_view("from_ce1", 8), ComponentKind::Link, 37},
    {std::string_view("ce2.l2", 6), ComponentKind::Storage, 28},
    {std::string_view("ce2.cu0.cube", 12), ComponentKind::Compute, 32},
    {std::string_view("ce2.cu0.simd", 12), ComponentKind::Compute, 33},
    {std::string_view("ce2.cu0.sfu", 11), ComponentKind::Compute, 34},
    {std::string_view("ce2.cu0.shfl", 12), ComponentKind::Compute, 35},
    {std::string_view("ce2.cu0.tsm", 11), ComponentKind::Storage, 29},
    {std::string_view("ce2.cu0.kvd", 11), ComponentKind::Storage, 30},
    {std::string_view("ce2.cu0.register", 16), ComponentKind::Register, 31},
    {std::string_view("ce2.to_cu0_tsm", 14), ComponentKind::Link, 38},
    {std::string_view("ce2.from_cu0_tsm", 16), ComponentKind::Link, 39},
    {std::string_view("ce2.to_cu0_kvd", 14), ComponentKind::Link, 40},
    {std::string_view("ce2.from_cu0_kvd", 16), ComponentKind::Link, 41},
    {std::string_view("ce2.cu1.cube", 12), ComponentKind::Compute, 36},
    {std::string_view("ce2.cu1.simd", 12), ComponentKind::Compute, 37},
    {std::string_view("ce2.cu1.sfu", 11), ComponentKind::Compute, 38},
    {std::string_view("ce2.cu1.shfl", 12), ComponentKind::Compute, 39},
    {std::string_view("ce2.cu1.tsm", 11), ComponentKind::Storage, 32},
    {std::string_view("ce2.cu1.kvd", 11), ComponentKind::Storage, 33},
    {std::string_view("ce2.cu1.register", 16), ComponentKind::Register, 34},
    {std::string_view("ce2.to_cu1_tsm", 14), ComponentKind::Link, 42},
    {std::string_view("ce2.from_cu1_tsm", 16), ComponentKind::Link, 43},
    {std::string_view("ce2.to_cu1_kvd", 14), ComponentKind::Link, 44},
    {std::string_view("ce2.from_cu1_kvd", 16), ComponentKind::Link, 45},
    {std::string_view("ce2.cu2.cube", 12), ComponentKind::Compute, 40},
    {std::string_view("ce2.cu2.simd", 12), ComponentKind::Compute, 41},
    {std::string_view("ce2.cu2.sfu", 11), ComponentKind::Compute, 42},
    {std::string_view("ce2.cu2.shfl", 12), ComponentKind::Compute, 43},
    {std::string_view("ce2.cu2.tsm", 11), ComponentKind::Storage, 35},
    {std::string_view("ce2.cu2.kvd", 11), ComponentKind::Storage, 36},
    {std::string_view("ce2.cu2.register", 16), ComponentKind::Register, 37},
    {std::string_view("ce2.to_cu2_tsm", 14), ComponentKind::Link, 46},
    {std::string_view("ce2.from_cu2_tsm", 16), ComponentKind::Link, 47},
    {std::string_view("ce2.to_cu2_kvd", 14), ComponentKind::Link, 48},
    {std::string_view("ce2.from_cu2_kvd", 16), ComponentKind::Link, 49},
    {std::string_view("ce2.cu3.cube", 12), ComponentKind::Compute, 44},
    {std::string_view("ce2.cu3.simd", 12), ComponentKind::Compute, 45},
    {std::string_view("ce2.cu3.sfu", 11), ComponentKind::Compute, 46},
    {std::string_view("ce2.cu3.shfl", 12), ComponentKind::Compute, 47},
    {std::string_view("ce2.cu3.tsm", 11), ComponentKind::Storage, 38},
    {std::string_view("ce2.cu3.kvd", 11), ComponentKind::Storage, 39},
    {std::string_view("ce2.cu3.register", 16), ComponentKind::Register, 40},
    {std::string_view("ce2.to_cu3_tsm", 14), ComponentKind::Link, 50},
    {std::string_view("ce2.from_cu3_tsm", 16), ComponentKind::Link, 51},
    {std::string_view("ce2.to_cu3_kvd", 14), ComponentKind::Link, 52},
    {std::string_view("ce2.from_cu3_kvd", 16), ComponentKind::Link, 53},
    {std::string_view("to_ce2", 6), ComponentKind::Link, 54},
    {std::string_view("from_ce2", 8), ComponentKind::Link, 55},
    {std::string_view("ce3.l2", 6), ComponentKind::Storage, 41},
    {std::string_view("ce3.cu0.cube", 12), ComponentKind::Compute, 48},
    {std::string_view("ce3.cu0.simd", 12), ComponentKind::Compute, 49},
    {std::string_view("ce3.cu0.sfu", 11), ComponentKind::Compute, 50},
    {std::string_view("ce3.cu0.shfl", 12), ComponentKind::Compute, 51},
    {std::string_view("ce3.cu0.tsm", 11), ComponentKind::Storage, 42},
    {std::string_view("ce3.cu0.kvd", 11), ComponentKind::Storage, 43},
    {std::string_view("ce3.cu0.register", 16), ComponentKind::Register, 44},
    {std::string_view("ce3.to_cu0_tsm", 14), ComponentKind::Link, 56},
    {std::string_view("ce3.from_cu0_tsm", 16), ComponentKind::Link, 57},
    {std::string_view("ce3.to_cu0_kvd", 14), ComponentKind::Link, 58},
    {std::string_view("ce3.from_cu0_kvd", 16), ComponentKind::Link, 59},
    {std::string_view("ce3.cu1.cube", 12), ComponentKind::Compute, 52},
    {std::string_view("ce3.cu1.simd", 12), ComponentKind::Compute, 53},
    {std::string_view("ce3.cu1.sfu", 11), ComponentKind::Compute, 54},
    {std::string_view("ce3.cu1.shfl", 12), ComponentKind::Compute, 55},
    {std::string_view("ce3.cu1.tsm", 11), ComponentKind::Storage, 45},
    {std::string_view("ce3.cu1.kvd", 11), ComponentKind::Storage, 46},
    {std::string_view("ce3.cu1.register", 16), ComponentKind::Register, 47},
    {std::string_view("ce3.to_cu1_tsm", 14), ComponentKind::Link, 60},
    {std::string_view("ce3.from_cu1_tsm", 16), ComponentKind::Link, 61},
    {std::string_view("ce3.to_cu1_kvd", 14), ComponentKind::Link, 62},
    {std::string_view("ce3.from_cu1_kvd", 16), ComponentKind::Link, 63},
    {std::string_view("ce3.cu2.cube", 12), ComponentKind::Compute, 56},
    {std::string_view("ce3.cu2.simd", 12), ComponentKind::Compute, 57},
    {std::string_view("ce3.cu2.sfu", 11), ComponentKind::Compute, 58},
    {std::string_view("ce3.cu2.shfl", 12), ComponentKind::Compute, 59},
    {std::string_view("ce3.cu2.tsm", 11), ComponentKind::Storage, 48},
    {std::string_view("ce3.cu2.kvd", 11), ComponentKind::Storage, 49},
    {std::string_view("ce3.cu2.register", 16), ComponentKind::Register, 50},
    {std::string_view("ce3.to_cu2_tsm", 14), ComponentKind::Link, 64},
    {std::string_view("ce3.from_cu2_tsm", 16), ComponentKind::Link, 65},
    {std::string_view("ce3.to_cu2_kvd", 14), ComponentKind::Link, 66},
    {std::string_view("ce3.from_cu2_kvd", 16), ComponentKind::Link, 67},
    {std::string_view("ce3.cu3.cube", 12), ComponentKind::Compute, 60},
    {std::string_view("ce3.cu3.simd", 12), ComponentKind::Compute, 61},
    {std::string_view("ce3.cu3.sfu", 11), ComponentKind::Compute, 62},
    {std::string_view("ce3.cu3.shfl", 12), ComponentKind::Compute, 63},
    {std::string_view("ce3.cu3.tsm", 11), ComponentKind::Storage, 51},
    {std::string_view("ce3.cu3.kvd", 11), ComponentKind::Storage, 52},
    {std::string_view("ce3.cu3.register", 16), ComponentKind::Register, 53},
    {std::string_view("ce3.to_cu3_tsm", 14), ComponentKind::Link, 68},
    {std::string_view("ce3.from_cu3_tsm", 16), ComponentKind::Link, 69},
    {std::string_view("ce3.to_cu3_kvd", 14), ComponentKind::Link, 70},
    {std::string_view("ce3.from_cu3_kvd", 16), ComponentKind::Link, 71},
    {std::string_view("to_ce3", 6), ComponentKind::Link, 72},
    {std::string_view("from_ce3", 8), ComponentKind::Link, 73},
    {std::string_view("ce4.l2", 6), ComponentKind::Storage, 54},
    {std::string_view("ce4.cu0.cube", 12), ComponentKind::Compute, 64},
    {std::string_view("ce4.cu0.simd", 12), ComponentKind::Compute, 65},
    {std::string_view("ce4.cu0.sfu", 11), ComponentKind::Compute, 66},
    {std::string_view("ce4.cu0.shfl", 12), ComponentKind::Compute, 67},
    {std::string_view("ce4.cu0.tsm", 11), ComponentKind::Storage, 55},
    {std::string_view("ce4.cu0.kvd", 11), ComponentKind::Storage, 56},
    {std::string_view("ce4.cu0.register", 16), ComponentKind::Register, 57},
    {std::string_view("ce4.to_cu0_tsm", 14), ComponentKind::Link, 74},
    {std::string_view("ce4.from_cu0_tsm", 16), ComponentKind::Link, 75},
    {std::string_view("ce4.to_cu0_kvd", 14), ComponentKind::Link, 76},
    {std::string_view("ce4.from_cu0_kvd", 16), ComponentKind::Link, 77},
    {std::string_view("ce4.cu1.cube", 12), ComponentKind::Compute, 68},
    {std::string_view("ce4.cu1.simd", 12), ComponentKind::Compute, 69},
    {std::string_view("ce4.cu1.sfu", 11), ComponentKind::Compute, 70},
    {std::string_view("ce4.cu1.shfl", 12), ComponentKind::Compute, 71},
    {std::string_view("ce4.cu1.tsm", 11), ComponentKind::Storage, 58},
    {std::string_view("ce4.cu1.kvd", 11), ComponentKind::Storage, 59},
    {std::string_view("ce4.cu1.register", 16), ComponentKind::Register, 60},
    {std::string_view("ce4.to_cu1_tsm", 14), ComponentKind::Link, 78},
    {std::string_view("ce4.from_cu1_tsm", 16), ComponentKind::Link, 79},
    {std::string_view("ce4.to_cu1_kvd", 14), ComponentKind::Link, 80},
    {std::string_view("ce4.from_cu1_kvd", 16), ComponentKind::Link, 81},
    {std::string_view("ce4.cu2.cube", 12), ComponentKind::Compute, 72},
    {std::string_view("ce4.cu2.simd", 12), ComponentKind::Compute, 73},
    {std::string_view("ce4.cu2.sfu", 11), ComponentKind::Compute, 74},
    {std::string_view("ce4.cu2.shfl", 12), ComponentKind::Compute, 75},
    {std::string_view("ce4.cu2.tsm", 11), ComponentKind::Storage, 61},
    {std::string_view("ce4.cu2.kvd", 11), ComponentKind::Storage, 62},
    {std::string_view("ce4.cu2.register", 16), ComponentKind::Register, 63},
    {std::string_view("ce4.to_cu2_tsm", 14), ComponentKind::Link, 82},
    {std::string_view("ce4.from_cu2_tsm", 16), ComponentKind::Link, 83},
    {std::string_view("ce4.to_cu2_kvd", 14), ComponentKind::Link, 84},
    {std::string_view("ce4.from_cu2_kvd", 16), ComponentKind::Link, 85},
    {std::string_view("ce4.cu3.cube", 12), ComponentKind::Compute, 76},
    {std::string_view("ce4.cu3.simd", 12), ComponentKind::Compute, 77},
    {std::string_view("ce4.cu3.sfu", 11), ComponentKind::Compute, 78},
    {std::string_view("ce4.cu3.shfl", 12), ComponentKind::Compute, 79},
    {std::string_view("ce4.cu3.tsm", 11), ComponentKind::Storage, 64},
    {std::string_view("ce4.cu3.kvd", 11), ComponentKind::Storage, 65},
    {std::string_view("ce4.cu3.register", 16), ComponentKind::Register, 66},
    {std::string_view("ce4.to_cu3_tsm", 14), ComponentKind::Link, 86},
    {std::string_view("ce4.from_cu3_tsm", 16), ComponentKind::Link, 87},
    {std::string_view("ce4.to_cu3_kvd", 14), ComponentKind::Link, 88},
    {std::string_view("ce4.from_cu3_kvd", 16), ComponentKind::Link, 89},
    {std::string_view("to_ce4", 6), ComponentKind::Link, 90},
    {std::string_view("from_ce4", 8), ComponentKind::Link, 91},
    {std::string_view("ce5.l2", 6), ComponentKind::Storage, 67},
    {std::string_view("ce5.cu0.cube", 12), ComponentKind::Compute, 80},
    {std::string_view("ce5.cu0.simd", 12), ComponentKind::Compute, 81},
    {std::string_view("ce5.cu0.sfu", 11), ComponentKind::Compute, 82},
    {std::string_view("ce5.cu0.shfl", 12), ComponentKind::Compute, 83},
    {std::string_view("ce5.cu0.tsm", 11), ComponentKind::Storage, 68},
    {std::string_view("ce5.cu0.kvd", 11), ComponentKind::Storage, 69},
    {std::string_view("ce5.cu0.register", 16), ComponentKind::Register, 70},
    {std::string_view("ce5.to_cu0_tsm", 14), ComponentKind::Link, 92},
    {std::string_view("ce5.from_cu0_tsm", 16), ComponentKind::Link, 93},
    {std::string_view("ce5.to_cu0_kvd", 14), ComponentKind::Link, 94},
    {std::string_view("ce5.from_cu0_kvd", 16), ComponentKind::Link, 95},
    {std::string_view("ce5.cu1.cube", 12), ComponentKind::Compute, 84},
    {std::string_view("ce5.cu1.simd", 12), ComponentKind::Compute, 85},
    {std::string_view("ce5.cu1.sfu", 11), ComponentKind::Compute, 86},
    {std::string_view("ce5.cu1.shfl", 12), ComponentKind::Compute, 87},
    {std::string_view("ce5.cu1.tsm", 11), ComponentKind::Storage, 71},
    {std::string_view("ce5.cu1.kvd", 11), ComponentKind::Storage, 72},
    {std::string_view("ce5.cu1.register", 16), ComponentKind::Register, 73},
    {std::string_view("ce5.to_cu1_tsm", 14), ComponentKind::Link, 96},
    {std::string_view("ce5.from_cu1_tsm", 16), ComponentKind::Link, 97},
    {std::string_view("ce5.to_cu1_kvd", 14), ComponentKind::Link, 98},
    {std::string_view("ce5.from_cu1_kvd", 16), ComponentKind::Link, 99},
    {std::string_view("ce5.cu2.cube", 12), ComponentKind::Compute, 88},
    {std::string_view("ce5.cu2.simd", 12), ComponentKind::Compute, 89},
    {std::string_view("ce5.cu2.sfu", 11), ComponentKind::Compute, 90},
    {std::string_view("ce5.cu2.shfl", 12), ComponentKind::Compute, 91},
    {std::string_view("ce5.cu2.tsm", 11), ComponentKind::Storage, 74},
    {std::string_view("ce5.cu2.kvd", 11), ComponentKind::Storage, 75},
    {std::string_view("ce5.cu2.register", 16), ComponentKind::Register, 76},
    {std::string_view("ce5.to_cu2_tsm", 14), ComponentKind::Link, 100},
    {std::string_view("ce5.from_cu2_tsm", 16), ComponentKind::Link, 101},
    {std::string_view("ce5.to_cu2_kvd", 14), ComponentKind::Link, 102},
    {std::string_view("ce5.from_cu2_kvd", 16), ComponentKind::Link, 103},
    {std::string_view("ce5.cu3.cube", 12), ComponentKind::Compute, 92},
    {std::string_view("ce5.cu3.simd", 12), ComponentKind::Compute, 93},
    {std::string_view("ce5.cu3.sfu", 11), ComponentKind::Compute, 94},
    {std::string_view("ce5.cu3.shfl", 12), ComponentKind::Compute, 95},
    {std::string_view("ce5.cu3.tsm", 11), ComponentKind::Storage, 77},
    {std::string_view("ce5.cu3.kvd", 11), ComponentKind::Storage, 78},
    {std::string_view("ce5.cu3.register", 16), ComponentKind::Register, 79},
    {std::string_view("ce5.to_cu3_tsm", 14), ComponentKind::Link, 104},
    {std::string_view("ce5.from_cu3_tsm", 16), ComponentKind::Link, 105},
    {std::string_view("ce5.to_cu3_kvd", 14), ComponentKind::Link, 106},
    {std::string_view("ce5.from_cu3_kvd", 16), ComponentKind::Link, 107},
    {std::string_view("to_ce5", 6), ComponentKind::Link, 108},
    {std::string_view("from_ce5", 8), ComponentKind::Link, 109},
    {std::string_view("ce6.l2", 6), ComponentKind::Storage, 80},
    {std::string_view("ce6.cu0.cube", 12), ComponentKind::Compute, 96},
    {std::string_view("ce6.cu0.simd", 12), ComponentKind::Compute, 97},
    {std::string_view("ce6.cu0.sfu", 11), ComponentKind::Compute, 98},
    {std::string_view("ce6.cu0.shfl", 12), ComponentKind::Compute, 99},
    {std::string_view("ce6.cu0.tsm", 11), ComponentKind::Storage, 81},
    {std::string_view("ce6.cu0.kvd", 11), ComponentKind::Storage, 82},
    {std::string_view("ce6.cu0.register", 16), ComponentKind::Register, 83},
    {std::string_view("ce6.to_cu0_tsm", 14), ComponentKind::Link, 110},
    {std::string_view("ce6.from_cu0_tsm", 16), ComponentKind::Link, 111},
    {std::string_view("ce6.to_cu0_kvd", 14), ComponentKind::Link, 112},
    {std::string_view("ce6.from_cu0_kvd", 16), ComponentKind::Link, 113},
    {std::string_view("ce6.cu1.cube", 12), ComponentKind::Compute, 100},
    {std::string_view("ce6.cu1.simd", 12), ComponentKind::Compute, 101},
    {std::string_view("ce6.cu1.sfu", 11), ComponentKind::Compute, 102},
    {std::string_view("ce6.cu1.shfl", 12), ComponentKind::Compute, 103},
    {std::string_view("ce6.cu1.tsm", 11), ComponentKind::Storage, 84},
    {std::string_view("ce6.cu1.kvd", 11), ComponentKind::Storage, 85},
    {std::string_view("ce6.cu1.register", 16), ComponentKind::Register, 86},
    {std::string_view("ce6.to_cu1_tsm", 14), ComponentKind::Link, 114},
    {std::string_view("ce6.from_cu1_tsm", 16), ComponentKind::Link, 115},
    {std::string_view("ce6.to_cu1_kvd", 14), ComponentKind::Link, 116},
    {std::string_view("ce6.from_cu1_kvd", 16), ComponentKind::Link, 117},
    {std::string_view("ce6.cu2.cube", 12), ComponentKind::Compute, 104},
    {std::string_view("ce6.cu2.simd", 12), ComponentKind::Compute, 105},
    {std::string_view("ce6.cu2.sfu", 11), ComponentKind::Compute, 106},
    {std::string_view("ce6.cu2.shfl", 12), ComponentKind::Compute, 107},
    {std::string_view("ce6.cu2.tsm", 11), ComponentKind::Storage, 87},
    {std::string_view("ce6.cu2.kvd", 11), ComponentKind::Storage, 88},
    {std::string_view("ce6.cu2.register", 16), ComponentKind::Register, 89},
    {std::string_view("ce6.to_cu2_tsm", 14), ComponentKind::Link, 118},
    {std::string_view("ce6.from_cu2_tsm", 16), ComponentKind::Link, 119},
    {std::string_view("ce6.to_cu2_kvd", 14), ComponentKind::Link, 120},
    {std::string_view("ce6.from_cu2_kvd", 16), ComponentKind::Link, 121},
    {std::string_view("ce6.cu3.cube", 12), ComponentKind::Compute, 108},
    {std::string_view("ce6.cu3.simd", 12), ComponentKind::Compute, 109},
    {std::string_view("ce6.cu3.sfu", 11), ComponentKind::Compute, 110},
    {std::string_view("ce6.cu3.shfl", 12), ComponentKind::Compute, 111},
    {std::string_view("ce6.cu3.tsm", 11), ComponentKind::Storage, 90},
    {std::string_view("ce6.cu3.kvd", 11), ComponentKind::Storage, 91},
    {std::string_view("ce6.cu3.register", 16), ComponentKind::Register, 92},
    {std::string_view("ce6.to_cu3_tsm", 14), ComponentKind::Link, 122},
    {std::string_view("ce6.from_cu3_tsm", 16), ComponentKind::Link, 123},
    {std::string_view("ce6.to_cu3_kvd", 14), ComponentKind::Link, 124},
    {std::string_view("ce6.from_cu3_kvd", 16), ComponentKind::Link, 125},
    {std::string_view("to_ce6", 6), ComponentKind::Link, 126},
    {std::string_view("from_ce6", 8), ComponentKind::Link, 127},
    {std::string_view("ce7.l2", 6), ComponentKind::Storage, 93},
    {std::string_view("ce7.cu0.cube", 12), ComponentKind::Compute, 112},
    {std::string_view("ce7.cu0.simd", 12), ComponentKind::Compute, 113},
    {std::string_view("ce7.cu0.sfu", 11), ComponentKind::Compute, 114},
    {std::string_view("ce7.cu0.shfl", 12), ComponentKind::Compute, 115},
    {std::string_view("ce7.cu0.tsm", 11), ComponentKind::Storage, 94},
    {std::string_view("ce7.cu0.kvd", 11), ComponentKind::Storage, 95},
    {std::string_view("ce7.cu0.register", 16), ComponentKind::Register, 96},
    {std::string_view("ce7.to_cu0_tsm", 14), ComponentKind::Link, 128},
    {std::string_view("ce7.from_cu0_tsm", 16), ComponentKind::Link, 129},
    {std::string_view("ce7.to_cu0_kvd", 14), ComponentKind::Link, 130},
    {std::string_view("ce7.from_cu0_kvd", 16), ComponentKind::Link, 131},
    {std::string_view("ce7.cu1.cube", 12), ComponentKind::Compute, 116},
    {std::string_view("ce7.cu1.simd", 12), ComponentKind::Compute, 117},
    {std::string_view("ce7.cu1.sfu", 11), ComponentKind::Compute, 118},
    {std::string_view("ce7.cu1.shfl", 12), ComponentKind::Compute, 119},
    {std::string_view("ce7.cu1.tsm", 11), ComponentKind::Storage, 97},
    {std::string_view("ce7.cu1.kvd", 11), ComponentKind::Storage, 98},
    {std::string_view("ce7.cu1.register", 16), ComponentKind::Register, 99},
    {std::string_view("ce7.to_cu1_tsm", 14), ComponentKind::Link, 132},
    {std::string_view("ce7.from_cu1_tsm", 16), ComponentKind::Link, 133},
    {std::string_view("ce7.to_cu1_kvd", 14), ComponentKind::Link, 134},
    {std::string_view("ce7.from_cu1_kvd", 16), ComponentKind::Link, 135},
    {std::string_view("ce7.cu2.cube", 12), ComponentKind::Compute, 120},
    {std::string_view("ce7.cu2.simd", 12), ComponentKind::Compute, 121},
    {std::string_view("ce7.cu2.sfu", 11), ComponentKind::Compute, 122},
    {std::string_view("ce7.cu2.shfl", 12), ComponentKind::Compute, 123},
    {std::string_view("ce7.cu2.tsm", 11), ComponentKind::Storage, 100},
    {std::string_view("ce7.cu2.kvd", 11), ComponentKind::Storage, 101},
    {std::string_view("ce7.cu2.register", 16), ComponentKind::Register, 102},
    {std::string_view("ce7.to_cu2_tsm", 14), ComponentKind::Link, 136},
    {std::string_view("ce7.from_cu2_tsm", 16), ComponentKind::Link, 137},
    {std::string_view("ce7.to_cu2_kvd", 14), ComponentKind::Link, 138},
    {std::string_view("ce7.from_cu2_kvd", 16), ComponentKind::Link, 139},
    {std::string_view("ce7.cu3.cube", 12), ComponentKind::Compute, 124},
    {std::string_view("ce7.cu3.simd", 12), ComponentKind::Compute, 125},
    {std::string_view("ce7.cu3.sfu", 11), ComponentKind::Compute, 126},
    {std::string_view("ce7.cu3.shfl", 12), ComponentKind::Compute, 127},
    {std::string_view("ce7.cu3.tsm", 11), ComponentKind::Storage, 103},
    {std::string_view("ce7.cu3.kvd", 11), ComponentKind::Storage, 104},
    {std::string_view("ce7.cu3.register", 16), ComponentKind::Register, 105},
    {std::string_view("ce7.to_cu3_tsm", 14), ComponentKind::Link, 140},
    {std::string_view("ce7.from_cu3_tsm", 16), ComponentKind::Link, 141},
    {std::string_view("ce7.to_cu3_kvd", 14), ComponentKind::Link, 142},
    {std::string_view("ce7.from_cu3_kvd", 16), ComponentKind::Link, 143},
    {std::string_view("to_ce7", 6), ComponentKind::Link, 144},
    {std::string_view("from_ce7", 8), ComponentKind::Link, 145},
    {std::string_view("ce8.l2", 6), ComponentKind::Storage, 106},
    {std::string_view("ce8.cu0.cube", 12), ComponentKind::Compute, 128},
    {std::string_view("ce8.cu0.simd", 12), ComponentKind::Compute, 129},
    {std::string_view("ce8.cu0.sfu", 11), ComponentKind::Compute, 130},
    {std::string_view("ce8.cu0.shfl", 12), ComponentKind::Compute, 131},
    {std::string_view("ce8.cu0.tsm", 11), ComponentKind::Storage, 107},
    {std::string_view("ce8.cu0.kvd", 11), ComponentKind::Storage, 108},
    {std::string_view("ce8.cu0.register", 16), ComponentKind::Register, 109},
    {std::string_view("ce8.to_cu0_tsm", 14), ComponentKind::Link, 146},
    {std::string_view("ce8.from_cu0_tsm", 16), ComponentKind::Link, 147},
    {std::string_view("ce8.to_cu0_kvd", 14), ComponentKind::Link, 148},
    {std::string_view("ce8.from_cu0_kvd", 16), ComponentKind::Link, 149},
    {std::string_view("ce8.cu1.cube", 12), ComponentKind::Compute, 132},
    {std::string_view("ce8.cu1.simd", 12), ComponentKind::Compute, 133},
    {std::string_view("ce8.cu1.sfu", 11), ComponentKind::Compute, 134},
    {std::string_view("ce8.cu1.shfl", 12), ComponentKind::Compute, 135},
    {std::string_view("ce8.cu1.tsm", 11), ComponentKind::Storage, 110},
    {std::string_view("ce8.cu1.kvd", 11), ComponentKind::Storage, 111},
    {std::string_view("ce8.cu1.register", 16), ComponentKind::Register, 112},
    {std::string_view("ce8.to_cu1_tsm", 14), ComponentKind::Link, 150},
    {std::string_view("ce8.from_cu1_tsm", 16), ComponentKind::Link, 151},
    {std::string_view("ce8.to_cu1_kvd", 14), ComponentKind::Link, 152},
    {std::string_view("ce8.from_cu1_kvd", 16), ComponentKind::Link, 153},
    {std::string_view("ce8.cu2.cube", 12), ComponentKind::Compute, 136},
    {std::string_view("ce8.cu2.simd", 12), ComponentKind::Compute, 137},
    {std::string_view("ce8.cu2.sfu", 11), ComponentKind::Compute, 138},
    {std::string_view("ce8.cu2.shfl", 12), ComponentKind::Compute, 139},
    {std::string_view("ce8.cu2.tsm", 11), ComponentKind::Storage, 113},
    {std::string_view("ce8.cu2.kvd", 11), ComponentKind::Storage, 114},
    {std::string_view("ce8.cu2.register", 16), ComponentKind::Register, 115},
    {std::string_view("ce8.to_cu2_tsm", 14), ComponentKind::Link, 154},
    {std::string_view("ce8.from_cu2_tsm", 16), ComponentKind::Link, 155},
    {std::string_view("ce8.to_cu2_kvd", 14), ComponentKind::Link, 156},
    {std::string_view("ce8.from_cu2_kvd", 16), ComponentKind::Link, 157},
    {std::string_view("ce8.cu3.cube", 12), ComponentKind::Compute, 140},
    {std::string_view("ce8.cu3.simd", 12), ComponentKind::Compute, 141},
    {std::string_view("ce8.cu3.sfu", 11), ComponentKind::Compute, 142},
    {std::string_view("ce8.cu3.shfl", 12), ComponentKind::Compute, 143},
    {std::string_view("ce8.cu3.tsm", 11), ComponentKind::Storage, 116},
    {std::string_view("ce8.cu3.kvd", 11), ComponentKind::Storage, 117},
    {std::string_view("ce8.cu3.register", 16), ComponentKind::Register, 118},
    {std::string_view("ce8.to_cu3_tsm", 14), ComponentKind::Link, 158},
    {std::string_view("ce8.from_cu3_tsm", 16), ComponentKind::Link, 159},
    {std::string_view("ce8.to_cu3_kvd", 14), ComponentKind::Link, 160},
    {std::string_view("ce8.from_cu3_kvd", 16), ComponentKind::Link, 161},
    {std::string_view("to_ce8", 6), ComponentKind::Link, 162},
    {std::string_view("from_ce8", 8), ComponentKind::Link, 163},
    {std::string_view("ce9.l2", 6), ComponentKind::Storage, 119},
    {std::string_view("ce9.cu0.cube", 12), ComponentKind::Compute, 144},
    {std::string_view("ce9.cu0.simd", 12), ComponentKind::Compute, 145},
    {std::string_view("ce9.cu0.sfu", 11), ComponentKind::Compute, 146},
    {std::string_view("ce9.cu0.shfl", 12), ComponentKind::Compute, 147},
    {std::string_view("ce9.cu0.tsm", 11), ComponentKind::Storage, 120},
    {std::string_view("ce9.cu0.kvd", 11), ComponentKind::Storage, 121},
    {std::string_view("ce9.cu0.register", 16), ComponentKind::Register, 122},
    {std::string_view("ce9.to_cu0_tsm", 14), ComponentKind::Link, 164},
    {std::string_view("ce9.from_cu0_tsm", 16), ComponentKind::Link, 165},
    {std::string_view("ce9.to_cu0_kvd", 14), ComponentKind::Link, 166},
    {std::string_view("ce9.from_cu0_kvd", 16), ComponentKind::Link, 167},
    {std::string_view("ce9.cu1.cube", 12), ComponentKind::Compute, 148},
    {std::string_view("ce9.cu1.simd", 12), ComponentKind::Compute, 149},
    {std::string_view("ce9.cu1.sfu", 11), ComponentKind::Compute, 150},
    {std::string_view("ce9.cu1.shfl", 12), ComponentKind::Compute, 151},
    {std::string_view("ce9.cu1.tsm", 11), ComponentKind::Storage, 123},
    {std::string_view("ce9.cu1.kvd", 11), ComponentKind::Storage, 124},
    {std::string_view("ce9.cu1.register", 16), ComponentKind::Register, 125},
    {std::string_view("ce9.to_cu1_tsm", 14), ComponentKind::Link, 168},
    {std::string_view("ce9.from_cu1_tsm", 16), ComponentKind::Link, 169},
    {std::string_view("ce9.to_cu1_kvd", 14), ComponentKind::Link, 170},
    {std::string_view("ce9.from_cu1_kvd", 16), ComponentKind::Link, 171},
    {std::string_view("ce9.cu2.cube", 12), ComponentKind::Compute, 152},
    {std::string_view("ce9.cu2.simd", 12), ComponentKind::Compute, 153},
    {std::string_view("ce9.cu2.sfu", 11), ComponentKind::Compute, 154},
    {std::string_view("ce9.cu2.shfl", 12), ComponentKind::Compute, 155},
    {std::string_view("ce9.cu2.tsm", 11), ComponentKind::Storage, 126},
    {std::string_view("ce9.cu2.kvd", 11), ComponentKind::Storage, 127},
    {std::string_view("ce9.cu2.register", 16), ComponentKind::Register, 128},
    {std::string_view("ce9.to_cu2_tsm", 14), ComponentKind::Link, 172},
    {std::string_view("ce9.from_cu2_tsm", 16), ComponentKind::Link, 173},
    {std::string_view("ce9.to_cu2_kvd", 14), ComponentKind::Link, 174},
    {std::string_view("ce9.from_cu2_kvd", 16), ComponentKind::Link, 175},
    {std::string_view("to_ce9", 6), ComponentKind::Link, 176},
    {std::string_view("from_ce9", 8), ComponentKind::Link, 177},
}};
constexpr std::array<Resource, 464> resources = {{
    {std::string_view("compute:ce0.cu0.cube", 20), ResourceKind::Compute, 0},
    {std::string_view("compute:ce0.cu0.simd", 20), ResourceKind::Compute, 1},
    {std::string_view("compute:ce0.cu0.sfu", 19), ResourceKind::Compute, 2},
    {std::string_view("compute:ce0.cu0.shfl", 20), ResourceKind::Compute, 3},
    {std::string_view("compute:ce0.cu1.cube", 20), ResourceKind::Compute, 4},
    {std::string_view("compute:ce0.cu1.simd", 20), ResourceKind::Compute, 5},
    {std::string_view("compute:ce0.cu1.sfu", 19), ResourceKind::Compute, 6},
    {std::string_view("compute:ce0.cu1.shfl", 20), ResourceKind::Compute, 7},
    {std::string_view("compute:ce0.cu2.cube", 20), ResourceKind::Compute, 8},
    {std::string_view("compute:ce0.cu2.simd", 20), ResourceKind::Compute, 9},
    {std::string_view("compute:ce0.cu2.sfu", 19), ResourceKind::Compute, 10},
    {std::string_view("compute:ce0.cu2.shfl", 20), ResourceKind::Compute, 11},
    {std::string_view("compute:ce0.cu3.cube", 20), ResourceKind::Compute, 12},
    {std::string_view("compute:ce0.cu3.simd", 20), ResourceKind::Compute, 13},
    {std::string_view("compute:ce0.cu3.sfu", 19), ResourceKind::Compute, 14},
    {std::string_view("compute:ce0.cu3.shfl", 20), ResourceKind::Compute, 15},
    {std::string_view("compute:ce1.cu0.cube", 20), ResourceKind::Compute, 16},
    {std::string_view("compute:ce1.cu0.simd", 20), ResourceKind::Compute, 17},
    {std::string_view("compute:ce1.cu0.sfu", 19), ResourceKind::Compute, 18},
    {std::string_view("compute:ce1.cu0.shfl", 20), ResourceKind::Compute, 19},
    {std::string_view("compute:ce1.cu1.cube", 20), ResourceKind::Compute, 20},
    {std::string_view("compute:ce1.cu1.simd", 20), ResourceKind::Compute, 21},
    {std::string_view("compute:ce1.cu1.sfu", 19), ResourceKind::Compute, 22},
    {std::string_view("compute:ce1.cu1.shfl", 20), ResourceKind::Compute, 23},
    {std::string_view("compute:ce1.cu2.cube", 20), ResourceKind::Compute, 24},
    {std::string_view("compute:ce1.cu2.simd", 20), ResourceKind::Compute, 25},
    {std::string_view("compute:ce1.cu2.sfu", 19), ResourceKind::Compute, 26},
    {std::string_view("compute:ce1.cu2.shfl", 20), ResourceKind::Compute, 27},
    {std::string_view("compute:ce1.cu3.cube", 20), ResourceKind::Compute, 28},
    {std::string_view("compute:ce1.cu3.simd", 20), ResourceKind::Compute, 29},
    {std::string_view("compute:ce1.cu3.sfu", 19), ResourceKind::Compute, 30},
    {std::string_view("compute:ce1.cu3.shfl", 20), ResourceKind::Compute, 31},
    {std::string_view("compute:ce2.cu0.cube", 20), ResourceKind::Compute, 32},
    {std::string_view("compute:ce2.cu0.simd", 20), ResourceKind::Compute, 33},
    {std::string_view("compute:ce2.cu0.sfu", 19), ResourceKind::Compute, 34},
    {std::string_view("compute:ce2.cu0.shfl", 20), ResourceKind::Compute, 35},
    {std::string_view("compute:ce2.cu1.cube", 20), ResourceKind::Compute, 36},
    {std::string_view("compute:ce2.cu1.simd", 20), ResourceKind::Compute, 37},
    {std::string_view("compute:ce2.cu1.sfu", 19), ResourceKind::Compute, 38},
    {std::string_view("compute:ce2.cu1.shfl", 20), ResourceKind::Compute, 39},
    {std::string_view("compute:ce2.cu2.cube", 20), ResourceKind::Compute, 40},
    {std::string_view("compute:ce2.cu2.simd", 20), ResourceKind::Compute, 41},
    {std::string_view("compute:ce2.cu2.sfu", 19), ResourceKind::Compute, 42},
    {std::string_view("compute:ce2.cu2.shfl", 20), ResourceKind::Compute, 43},
    {std::string_view("compute:ce2.cu3.cube", 20), ResourceKind::Compute, 44},
    {std::string_view("compute:ce2.cu3.simd", 20), ResourceKind::Compute, 45},
    {std::string_view("compute:ce2.cu3.sfu", 19), ResourceKind::Compute, 46},
    {std::string_view("compute:ce2.cu3.shfl", 20), ResourceKind::Compute, 47},
    {std::string_view("compute:ce3.cu0.cube", 20), ResourceKind::Compute, 48},
    {std::string_view("compute:ce3.cu0.simd", 20), ResourceKind::Compute, 49},
    {std::string_view("compute:ce3.cu0.sfu", 19), ResourceKind::Compute, 50},
    {std::string_view("compute:ce3.cu0.shfl", 20), ResourceKind::Compute, 51},
    {std::string_view("compute:ce3.cu1.cube", 20), ResourceKind::Compute, 52},
    {std::string_view("compute:ce3.cu1.simd", 20), ResourceKind::Compute, 53},
    {std::string_view("compute:ce3.cu1.sfu", 19), ResourceKind::Compute, 54},
    {std::string_view("compute:ce3.cu1.shfl", 20), ResourceKind::Compute, 55},
    {std::string_view("compute:ce3.cu2.cube", 20), ResourceKind::Compute, 56},
    {std::string_view("compute:ce3.cu2.simd", 20), ResourceKind::Compute, 57},
    {std::string_view("compute:ce3.cu2.sfu", 19), ResourceKind::Compute, 58},
    {std::string_view("compute:ce3.cu2.shfl", 20), ResourceKind::Compute, 59},
    {std::string_view("compute:ce3.cu3.cube", 20), ResourceKind::Compute, 60},
    {std::string_view("compute:ce3.cu3.simd", 20), ResourceKind::Compute, 61},
    {std::string_view("compute:ce3.cu3.sfu", 19), ResourceKind::Compute, 62},
    {std::string_view("compute:ce3.cu3.shfl", 20), ResourceKind::Compute, 63},
    {std::string_view("compute:ce4.cu0.cube", 20), ResourceKind::Compute, 64},
    {std::string_view("compute:ce4.cu0.simd", 20), ResourceKind::Compute, 65},
    {std::string_view("compute:ce4.cu0.sfu", 19), ResourceKind::Compute, 66},
    {std::string_view("compute:ce4.cu0.shfl", 20), ResourceKind::Compute, 67},
    {std::string_view("compute:ce4.cu1.cube", 20), ResourceKind::Compute, 68},
    {std::string_view("compute:ce4.cu1.simd", 20), ResourceKind::Compute, 69},
    {std::string_view("compute:ce4.cu1.sfu", 19), ResourceKind::Compute, 70},
    {std::string_view("compute:ce4.cu1.shfl", 20), ResourceKind::Compute, 71},
    {std::string_view("compute:ce4.cu2.cube", 20), ResourceKind::Compute, 72},
    {std::string_view("compute:ce4.cu2.simd", 20), ResourceKind::Compute, 73},
    {std::string_view("compute:ce4.cu2.sfu", 19), ResourceKind::Compute, 74},
    {std::string_view("compute:ce4.cu2.shfl", 20), ResourceKind::Compute, 75},
    {std::string_view("compute:ce4.cu3.cube", 20), ResourceKind::Compute, 76},
    {std::string_view("compute:ce4.cu3.simd", 20), ResourceKind::Compute, 77},
    {std::string_view("compute:ce4.cu3.sfu", 19), ResourceKind::Compute, 78},
    {std::string_view("compute:ce4.cu3.shfl", 20), ResourceKind::Compute, 79},
    {std::string_view("compute:ce5.cu0.cube", 20), ResourceKind::Compute, 80},
    {std::string_view("compute:ce5.cu0.simd", 20), ResourceKind::Compute, 81},
    {std::string_view("compute:ce5.cu0.sfu", 19), ResourceKind::Compute, 82},
    {std::string_view("compute:ce5.cu0.shfl", 20), ResourceKind::Compute, 83},
    {std::string_view("compute:ce5.cu1.cube", 20), ResourceKind::Compute, 84},
    {std::string_view("compute:ce5.cu1.simd", 20), ResourceKind::Compute, 85},
    {std::string_view("compute:ce5.cu1.sfu", 19), ResourceKind::Compute, 86},
    {std::string_view("compute:ce5.cu1.shfl", 20), ResourceKind::Compute, 87},
    {std::string_view("compute:ce5.cu2.cube", 20), ResourceKind::Compute, 88},
    {std::string_view("compute:ce5.cu2.simd", 20), ResourceKind::Compute, 89},
    {std::string_view("compute:ce5.cu2.sfu", 19), ResourceKind::Compute, 90},
    {std::string_view("compute:ce5.cu2.shfl", 20), ResourceKind::Compute, 91},
    {std::string_view("compute:ce5.cu3.cube", 20), ResourceKind::Compute, 92},
    {std::string_view("compute:ce5.cu3.simd", 20), ResourceKind::Compute, 93},
    {std::string_view("compute:ce5.cu3.sfu", 19), ResourceKind::Compute, 94},
    {std::string_view("compute:ce5.cu3.shfl", 20), ResourceKind::Compute, 95},
    {std::string_view("compute:ce6.cu0.cube", 20), ResourceKind::Compute, 96},
    {std::string_view("compute:ce6.cu0.simd", 20), ResourceKind::Compute, 97},
    {std::string_view("compute:ce6.cu0.sfu", 19), ResourceKind::Compute, 98},
    {std::string_view("compute:ce6.cu0.shfl", 20), ResourceKind::Compute, 99},
    {std::string_view("compute:ce6.cu1.cube", 20), ResourceKind::Compute, 100},
    {std::string_view("compute:ce6.cu1.simd", 20), ResourceKind::Compute, 101},
    {std::string_view("compute:ce6.cu1.sfu", 19), ResourceKind::Compute, 102},
    {std::string_view("compute:ce6.cu1.shfl", 20), ResourceKind::Compute, 103},
    {std::string_view("compute:ce6.cu2.cube", 20), ResourceKind::Compute, 104},
    {std::string_view("compute:ce6.cu2.simd", 20), ResourceKind::Compute, 105},
    {std::string_view("compute:ce6.cu2.sfu", 19), ResourceKind::Compute, 106},
    {std::string_view("compute:ce6.cu2.shfl", 20), ResourceKind::Compute, 107},
    {std::string_view("compute:ce6.cu3.cube", 20), ResourceKind::Compute, 108},
    {std::string_view("compute:ce6.cu3.simd", 20), ResourceKind::Compute, 109},
    {std::string_view("compute:ce6.cu3.sfu", 19), ResourceKind::Compute, 110},
    {std::string_view("compute:ce6.cu3.shfl", 20), ResourceKind::Compute, 111},
    {std::string_view("compute:ce7.cu0.cube", 20), ResourceKind::Compute, 112},
    {std::string_view("compute:ce7.cu0.simd", 20), ResourceKind::Compute, 113},
    {std::string_view("compute:ce7.cu0.sfu", 19), ResourceKind::Compute, 114},
    {std::string_view("compute:ce7.cu0.shfl", 20), ResourceKind::Compute, 115},
    {std::string_view("compute:ce7.cu1.cube", 20), ResourceKind::Compute, 116},
    {std::string_view("compute:ce7.cu1.simd", 20), ResourceKind::Compute, 117},
    {std::string_view("compute:ce7.cu1.sfu", 19), ResourceKind::Compute, 118},
    {std::string_view("compute:ce7.cu1.shfl", 20), ResourceKind::Compute, 119},
    {std::string_view("compute:ce7.cu2.cube", 20), ResourceKind::Compute, 120},
    {std::string_view("compute:ce7.cu2.simd", 20), ResourceKind::Compute, 121},
    {std::string_view("compute:ce7.cu2.sfu", 19), ResourceKind::Compute, 122},
    {std::string_view("compute:ce7.cu2.shfl", 20), ResourceKind::Compute, 123},
    {std::string_view("compute:ce7.cu3.cube", 20), ResourceKind::Compute, 124},
    {std::string_view("compute:ce7.cu3.simd", 20), ResourceKind::Compute, 125},
    {std::string_view("compute:ce7.cu3.sfu", 19), ResourceKind::Compute, 126},
    {std::string_view("compute:ce7.cu3.shfl", 20), ResourceKind::Compute, 127},
    {std::string_view("compute:ce8.cu0.cube", 20), ResourceKind::Compute, 128},
    {std::string_view("compute:ce8.cu0.simd", 20), ResourceKind::Compute, 129},
    {std::string_view("compute:ce8.cu0.sfu", 19), ResourceKind::Compute, 130},
    {std::string_view("compute:ce8.cu0.shfl", 20), ResourceKind::Compute, 131},
    {std::string_view("compute:ce8.cu1.cube", 20), ResourceKind::Compute, 132},
    {std::string_view("compute:ce8.cu1.simd", 20), ResourceKind::Compute, 133},
    {std::string_view("compute:ce8.cu1.sfu", 19), ResourceKind::Compute, 134},
    {std::string_view("compute:ce8.cu1.shfl", 20), ResourceKind::Compute, 135},
    {std::string_view("compute:ce8.cu2.cube", 20), ResourceKind::Compute, 136},
    {std::string_view("compute:ce8.cu2.simd", 20), ResourceKind::Compute, 137},
    {std::string_view("compute:ce8.cu2.sfu", 19), ResourceKind::Compute, 138},
    {std::string_view("compute:ce8.cu2.shfl", 20), ResourceKind::Compute, 139},
    {std::string_view("compute:ce8.cu3.cube", 20), ResourceKind::Compute, 140},
    {std::string_view("compute:ce8.cu3.simd", 20), ResourceKind::Compute, 141},
    {std::string_view("compute:ce8.cu3.sfu", 19), ResourceKind::Compute, 142},
    {std::string_view("compute:ce8.cu3.shfl", 20), ResourceKind::Compute, 143},
    {std::string_view("compute:ce9.cu0.cube", 20), ResourceKind::Compute, 144},
    {std::string_view("compute:ce9.cu0.simd", 20), ResourceKind::Compute, 145},
    {std::string_view("compute:ce9.cu0.sfu", 19), ResourceKind::Compute, 146},
    {std::string_view("compute:ce9.cu0.shfl", 20), ResourceKind::Compute, 147},
    {std::string_view("compute:ce9.cu1.cube", 20), ResourceKind::Compute, 148},
    {std::string_view("compute:ce9.cu1.simd", 20), ResourceKind::Compute, 149},
    {std::string_view("compute:ce9.cu1.sfu", 19), ResourceKind::Compute, 150},
    {std::string_view("compute:ce9.cu1.shfl", 20), ResourceKind::Compute, 151},
    {std::string_view("compute:ce9.cu2.cube", 20), ResourceKind::Compute, 152},
    {std::string_view("compute:ce9.cu2.simd", 20), ResourceKind::Compute, 153},
    {std::string_view("compute:ce9.cu2.sfu", 19), ResourceKind::Compute, 154},
    {std::string_view("compute:ce9.cu2.shfl", 20), ResourceKind::Compute, 155},
    {std::string_view("storage:hbm", 11), ResourceKind::Storage, 0},
    {std::string_view("storage:llc", 11), ResourceKind::Storage, 1},
    {std::string_view("storage:ce0.l2", 14), ResourceKind::Storage, 2},
    {std::string_view("storage:ce0.cu0.tsm", 19), ResourceKind::Storage, 3},
    {std::string_view("storage:ce0.cu0.kvd", 19), ResourceKind::Storage, 4},
    {std::string_view("storage:ce0.cu0.register", 24), ResourceKind::Storage, 5},
    {std::string_view("storage:ce0.cu1.tsm", 19), ResourceKind::Storage, 6},
    {std::string_view("storage:ce0.cu1.kvd", 19), ResourceKind::Storage, 7},
    {std::string_view("storage:ce0.cu1.register", 24), ResourceKind::Storage, 8},
    {std::string_view("storage:ce0.cu2.tsm", 19), ResourceKind::Storage, 9},
    {std::string_view("storage:ce0.cu2.kvd", 19), ResourceKind::Storage, 10},
    {std::string_view("storage:ce0.cu2.register", 24), ResourceKind::Storage, 11},
    {std::string_view("storage:ce0.cu3.tsm", 19), ResourceKind::Storage, 12},
    {std::string_view("storage:ce0.cu3.kvd", 19), ResourceKind::Storage, 13},
    {std::string_view("storage:ce0.cu3.register", 24), ResourceKind::Storage, 14},
    {std::string_view("storage:ce1.l2", 14), ResourceKind::Storage, 15},
    {std::string_view("storage:ce1.cu0.tsm", 19), ResourceKind::Storage, 16},
    {std::string_view("storage:ce1.cu0.kvd", 19), ResourceKind::Storage, 17},
    {std::string_view("storage:ce1.cu0.register", 24), ResourceKind::Storage, 18},
    {std::string_view("storage:ce1.cu1.tsm", 19), ResourceKind::Storage, 19},
    {std::string_view("storage:ce1.cu1.kvd", 19), ResourceKind::Storage, 20},
    {std::string_view("storage:ce1.cu1.register", 24), ResourceKind::Storage, 21},
    {std::string_view("storage:ce1.cu2.tsm", 19), ResourceKind::Storage, 22},
    {std::string_view("storage:ce1.cu2.kvd", 19), ResourceKind::Storage, 23},
    {std::string_view("storage:ce1.cu2.register", 24), ResourceKind::Storage, 24},
    {std::string_view("storage:ce1.cu3.tsm", 19), ResourceKind::Storage, 25},
    {std::string_view("storage:ce1.cu3.kvd", 19), ResourceKind::Storage, 26},
    {std::string_view("storage:ce1.cu3.register", 24), ResourceKind::Storage, 27},
    {std::string_view("storage:ce2.l2", 14), ResourceKind::Storage, 28},
    {std::string_view("storage:ce2.cu0.tsm", 19), ResourceKind::Storage, 29},
    {std::string_view("storage:ce2.cu0.kvd", 19), ResourceKind::Storage, 30},
    {std::string_view("storage:ce2.cu0.register", 24), ResourceKind::Storage, 31},
    {std::string_view("storage:ce2.cu1.tsm", 19), ResourceKind::Storage, 32},
    {std::string_view("storage:ce2.cu1.kvd", 19), ResourceKind::Storage, 33},
    {std::string_view("storage:ce2.cu1.register", 24), ResourceKind::Storage, 34},
    {std::string_view("storage:ce2.cu2.tsm", 19), ResourceKind::Storage, 35},
    {std::string_view("storage:ce2.cu2.kvd", 19), ResourceKind::Storage, 36},
    {std::string_view("storage:ce2.cu2.register", 24), ResourceKind::Storage, 37},
    {std::string_view("storage:ce2.cu3.tsm", 19), ResourceKind::Storage, 38},
    {std::string_view("storage:ce2.cu3.kvd", 19), ResourceKind::Storage, 39},
    {std::string_view("storage:ce2.cu3.register", 24), ResourceKind::Storage, 40},
    {std::string_view("storage:ce3.l2", 14), ResourceKind::Storage, 41},
    {std::string_view("storage:ce3.cu0.tsm", 19), ResourceKind::Storage, 42},
    {std::string_view("storage:ce3.cu0.kvd", 19), ResourceKind::Storage, 43},
    {std::string_view("storage:ce3.cu0.register", 24), ResourceKind::Storage, 44},
    {std::string_view("storage:ce3.cu1.tsm", 19), ResourceKind::Storage, 45},
    {std::string_view("storage:ce3.cu1.kvd", 19), ResourceKind::Storage, 46},
    {std::string_view("storage:ce3.cu1.register", 24), ResourceKind::Storage, 47},
    {std::string_view("storage:ce3.cu2.tsm", 19), ResourceKind::Storage, 48},
    {std::string_view("storage:ce3.cu2.kvd", 19), ResourceKind::Storage, 49},
    {std::string_view("storage:ce3.cu2.register", 24), ResourceKind::Storage, 50},
    {std::string_view("storage:ce3.cu3.tsm", 19), ResourceKind::Storage, 51},
    {std::string_view("storage:ce3.cu3.kvd", 19), ResourceKind::Storage, 52},
    {std::string_view("storage:ce3.cu3.register", 24), ResourceKind::Storage, 53},
    {std::string_view("storage:ce4.l2", 14), ResourceKind::Storage, 54},
    {std::string_view("storage:ce4.cu0.tsm", 19), ResourceKind::Storage, 55},
    {std::string_view("storage:ce4.cu0.kvd", 19), ResourceKind::Storage, 56},
    {std::string_view("storage:ce4.cu0.register", 24), ResourceKind::Storage, 57},
    {std::string_view("storage:ce4.cu1.tsm", 19), ResourceKind::Storage, 58},
    {std::string_view("storage:ce4.cu1.kvd", 19), ResourceKind::Storage, 59},
    {std::string_view("storage:ce4.cu1.register", 24), ResourceKind::Storage, 60},
    {std::string_view("storage:ce4.cu2.tsm", 19), ResourceKind::Storage, 61},
    {std::string_view("storage:ce4.cu2.kvd", 19), ResourceKind::Storage, 62},
    {std::string_view("storage:ce4.cu2.register", 24), ResourceKind::Storage, 63},
    {std::string_view("storage:ce4.cu3.tsm", 19), ResourceKind::Storage, 64},
    {std::string_view("storage:ce4.cu3.kvd", 19), ResourceKind::Storage, 65},
    {std::string_view("storage:ce4.cu3.register", 24), ResourceKind::Storage, 66},
    {std::string_view("storage:ce5.l2", 14), ResourceKind::Storage, 67},
    {std::string_view("storage:ce5.cu0.tsm", 19), ResourceKind::Storage, 68},
    {std::string_view("storage:ce5.cu0.kvd", 19), ResourceKind::Storage, 69},
    {std::string_view("storage:ce5.cu0.register", 24), ResourceKind::Storage, 70},
    {std::string_view("storage:ce5.cu1.tsm", 19), ResourceKind::Storage, 71},
    {std::string_view("storage:ce5.cu1.kvd", 19), ResourceKind::Storage, 72},
    {std::string_view("storage:ce5.cu1.register", 24), ResourceKind::Storage, 73},
    {std::string_view("storage:ce5.cu2.tsm", 19), ResourceKind::Storage, 74},
    {std::string_view("storage:ce5.cu2.kvd", 19), ResourceKind::Storage, 75},
    {std::string_view("storage:ce5.cu2.register", 24), ResourceKind::Storage, 76},
    {std::string_view("storage:ce5.cu3.tsm", 19), ResourceKind::Storage, 77},
    {std::string_view("storage:ce5.cu3.kvd", 19), ResourceKind::Storage, 78},
    {std::string_view("storage:ce5.cu3.register", 24), ResourceKind::Storage, 79},
    {std::string_view("storage:ce6.l2", 14), ResourceKind::Storage, 80},
    {std::string_view("storage:ce6.cu0.tsm", 19), ResourceKind::Storage, 81},
    {std::string_view("storage:ce6.cu0.kvd", 19), ResourceKind::Storage, 82},
    {std::string_view("storage:ce6.cu0.register", 24), ResourceKind::Storage, 83},
    {std::string_view("storage:ce6.cu1.tsm", 19), ResourceKind::Storage, 84},
    {std::string_view("storage:ce6.cu1.kvd", 19), ResourceKind::Storage, 85},
    {std::string_view("storage:ce6.cu1.register", 24), ResourceKind::Storage, 86},
    {std::string_view("storage:ce6.cu2.tsm", 19), ResourceKind::Storage, 87},
    {std::string_view("storage:ce6.cu2.kvd", 19), ResourceKind::Storage, 88},
    {std::string_view("storage:ce6.cu2.register", 24), ResourceKind::Storage, 89},
    {std::string_view("storage:ce6.cu3.tsm", 19), ResourceKind::Storage, 90},
    {std::string_view("storage:ce6.cu3.kvd", 19), ResourceKind::Storage, 91},
    {std::string_view("storage:ce6.cu3.register", 24), ResourceKind::Storage, 92},
    {std::string_view("storage:ce7.l2", 14), ResourceKind::Storage, 93},
    {std::string_view("storage:ce7.cu0.tsm", 19), ResourceKind::Storage, 94},
    {std::string_view("storage:ce7.cu0.kvd", 19), ResourceKind::Storage, 95},
    {std::string_view("storage:ce7.cu0.register", 24), ResourceKind::Storage, 96},
    {std::string_view("storage:ce7.cu1.tsm", 19), ResourceKind::Storage, 97},
    {std::string_view("storage:ce7.cu1.kvd", 19), ResourceKind::Storage, 98},
    {std::string_view("storage:ce7.cu1.register", 24), ResourceKind::Storage, 99},
    {std::string_view("storage:ce7.cu2.tsm", 19), ResourceKind::Storage, 100},
    {std::string_view("storage:ce7.cu2.kvd", 19), ResourceKind::Storage, 101},
    {std::string_view("storage:ce7.cu2.register", 24), ResourceKind::Storage, 102},
    {std::string_view("storage:ce7.cu3.tsm", 19), ResourceKind::Storage, 103},
    {std::string_view("storage:ce7.cu3.kvd", 19), ResourceKind::Storage, 104},
    {std::string_view("storage:ce7.cu3.register", 24), ResourceKind::Storage, 105},
    {std::string_view("storage:ce8.l2", 14), ResourceKind::Storage, 106},
    {std::string_view("storage:ce8.cu0.tsm", 19), ResourceKind::Storage, 107},
    {std::string_view("storage:ce8.cu0.kvd", 19), ResourceKind::Storage, 108},
    {std::string_view("storage:ce8.cu0.register", 24), ResourceKind::Storage, 109},
    {std::string_view("storage:ce8.cu1.tsm", 19), ResourceKind::Storage, 110},
    {std::string_view("storage:ce8.cu1.kvd", 19), ResourceKind::Storage, 111},
    {std::string_view("storage:ce8.cu1.register", 24), ResourceKind::Storage, 112},
    {std::string_view("storage:ce8.cu2.tsm", 19), ResourceKind::Storage, 113},
    {std::string_view("storage:ce8.cu2.kvd", 19), ResourceKind::Storage, 114},
    {std::string_view("storage:ce8.cu2.register", 24), ResourceKind::Storage, 115},
    {std::string_view("storage:ce8.cu3.tsm", 19), ResourceKind::Storage, 116},
    {std::string_view("storage:ce8.cu3.kvd", 19), ResourceKind::Storage, 117},
    {std::string_view("storage:ce8.cu3.register", 24), ResourceKind::Storage, 118},
    {std::string_view("storage:ce9.l2", 14), ResourceKind::Storage, 119},
    {std::string_view("storage:ce9.cu0.tsm", 19), ResourceKind::Storage, 120},
    {std::string_view("storage:ce9.cu0.kvd", 19), ResourceKind::Storage, 121},
    {std::string_view("storage:ce9.cu0.register", 24), ResourceKind::Storage, 122},
    {std::string_view("storage:ce9.cu1.tsm", 19), ResourceKind::Storage, 123},
    {std::string_view("storage:ce9.cu1.kvd", 19), ResourceKind::Storage, 124},
    {std::string_view("storage:ce9.cu1.register", 24), ResourceKind::Storage, 125},
    {std::string_view("storage:ce9.cu2.tsm", 19), ResourceKind::Storage, 126},
    {std::string_view("storage:ce9.cu2.kvd", 19), ResourceKind::Storage, 127},
    {std::string_view("storage:ce9.cu2.register", 24), ResourceKind::Storage, 128},
    {std::string_view("link:hbm_to_llc", 15), ResourceKind::Link, 0},
    {std::string_view("link:llc_to_hbm", 15), ResourceKind::Link, 1},
    {std::string_view("link:ce0.to_cu0_tsm", 19), ResourceKind::Link, 2},
    {std::string_view("link:ce0.from_cu0_tsm", 21), ResourceKind::Link, 3},
    {std::string_view("link:ce0.to_cu0_kvd", 19), ResourceKind::Link, 4},
    {std::string_view("link:ce0.from_cu0_kvd", 21), ResourceKind::Link, 5},
    {std::string_view("link:ce0.to_cu1_tsm", 19), ResourceKind::Link, 6},
    {std::string_view("link:ce0.from_cu1_tsm", 21), ResourceKind::Link, 7},
    {std::string_view("link:ce0.to_cu1_kvd", 19), ResourceKind::Link, 8},
    {std::string_view("link:ce0.from_cu1_kvd", 21), ResourceKind::Link, 9},
    {std::string_view("link:ce0.to_cu2_tsm", 19), ResourceKind::Link, 10},
    {std::string_view("link:ce0.from_cu2_tsm", 21), ResourceKind::Link, 11},
    {std::string_view("link:ce0.to_cu2_kvd", 19), ResourceKind::Link, 12},
    {std::string_view("link:ce0.from_cu2_kvd", 21), ResourceKind::Link, 13},
    {std::string_view("link:ce0.to_cu3_tsm", 19), ResourceKind::Link, 14},
    {std::string_view("link:ce0.from_cu3_tsm", 21), ResourceKind::Link, 15},
    {std::string_view("link:ce0.to_cu3_kvd", 19), ResourceKind::Link, 16},
    {std::string_view("link:ce0.from_cu3_kvd", 21), ResourceKind::Link, 17},
    {std::string_view("link:to_ce0", 11), ResourceKind::Link, 18},
    {std::string_view("link:from_ce0", 13), ResourceKind::Link, 19},
    {std::string_view("link:ce1.to_cu0_tsm", 19), ResourceKind::Link, 20},
    {std::string_view("link:ce1.from_cu0_tsm", 21), ResourceKind::Link, 21},
    {std::string_view("link:ce1.to_cu0_kvd", 19), ResourceKind::Link, 22},
    {std::string_view("link:ce1.from_cu0_kvd", 21), ResourceKind::Link, 23},
    {std::string_view("link:ce1.to_cu1_tsm", 19), ResourceKind::Link, 24},
    {std::string_view("link:ce1.from_cu1_tsm", 21), ResourceKind::Link, 25},
    {std::string_view("link:ce1.to_cu1_kvd", 19), ResourceKind::Link, 26},
    {std::string_view("link:ce1.from_cu1_kvd", 21), ResourceKind::Link, 27},
    {std::string_view("link:ce1.to_cu2_tsm", 19), ResourceKind::Link, 28},
    {std::string_view("link:ce1.from_cu2_tsm", 21), ResourceKind::Link, 29},
    {std::string_view("link:ce1.to_cu2_kvd", 19), ResourceKind::Link, 30},
    {std::string_view("link:ce1.from_cu2_kvd", 21), ResourceKind::Link, 31},
    {std::string_view("link:ce1.to_cu3_tsm", 19), ResourceKind::Link, 32},
    {std::string_view("link:ce1.from_cu3_tsm", 21), ResourceKind::Link, 33},
    {std::string_view("link:ce1.to_cu3_kvd", 19), ResourceKind::Link, 34},
    {std::string_view("link:ce1.from_cu3_kvd", 21), ResourceKind::Link, 35},
    {std::string_view("link:to_ce1", 11), ResourceKind::Link, 36},
    {std::string_view("link:from_ce1", 13), ResourceKind::Link, 37},
    {std::string_view("link:ce2.to_cu0_tsm", 19), ResourceKind::Link, 38},
    {std::string_view("link:ce2.from_cu0_tsm", 21), ResourceKind::Link, 39},
    {std::string_view("link:ce2.to_cu0_kvd", 19), ResourceKind::Link, 40},
    {std::string_view("link:ce2.from_cu0_kvd", 21), ResourceKind::Link, 41},
    {std::string_view("link:ce2.to_cu1_tsm", 19), ResourceKind::Link, 42},
    {std::string_view("link:ce2.from_cu1_tsm", 21), ResourceKind::Link, 43},
    {std::string_view("link:ce2.to_cu1_kvd", 19), ResourceKind::Link, 44},
    {std::string_view("link:ce2.from_cu1_kvd", 21), ResourceKind::Link, 45},
    {std::string_view("link:ce2.to_cu2_tsm", 19), ResourceKind::Link, 46},
    {std::string_view("link:ce2.from_cu2_tsm", 21), ResourceKind::Link, 47},
    {std::string_view("link:ce2.to_cu2_kvd", 19), ResourceKind::Link, 48},
    {std::string_view("link:ce2.from_cu2_kvd", 21), ResourceKind::Link, 49},
    {std::string_view("link:ce2.to_cu3_tsm", 19), ResourceKind::Link, 50},
    {std::string_view("link:ce2.from_cu3_tsm", 21), ResourceKind::Link, 51},
    {std::string_view("link:ce2.to_cu3_kvd", 19), ResourceKind::Link, 52},
    {std::string_view("link:ce2.from_cu3_kvd", 21), ResourceKind::Link, 53},
    {std::string_view("link:to_ce2", 11), ResourceKind::Link, 54},
    {std::string_view("link:from_ce2", 13), ResourceKind::Link, 55},
    {std::string_view("link:ce3.to_cu0_tsm", 19), ResourceKind::Link, 56},
    {std::string_view("link:ce3.from_cu0_tsm", 21), ResourceKind::Link, 57},
    {std::string_view("link:ce3.to_cu0_kvd", 19), ResourceKind::Link, 58},
    {std::string_view("link:ce3.from_cu0_kvd", 21), ResourceKind::Link, 59},
    {std::string_view("link:ce3.to_cu1_tsm", 19), ResourceKind::Link, 60},
    {std::string_view("link:ce3.from_cu1_tsm", 21), ResourceKind::Link, 61},
    {std::string_view("link:ce3.to_cu1_kvd", 19), ResourceKind::Link, 62},
    {std::string_view("link:ce3.from_cu1_kvd", 21), ResourceKind::Link, 63},
    {std::string_view("link:ce3.to_cu2_tsm", 19), ResourceKind::Link, 64},
    {std::string_view("link:ce3.from_cu2_tsm", 21), ResourceKind::Link, 65},
    {std::string_view("link:ce3.to_cu2_kvd", 19), ResourceKind::Link, 66},
    {std::string_view("link:ce3.from_cu2_kvd", 21), ResourceKind::Link, 67},
    {std::string_view("link:ce3.to_cu3_tsm", 19), ResourceKind::Link, 68},
    {std::string_view("link:ce3.from_cu3_tsm", 21), ResourceKind::Link, 69},
    {std::string_view("link:ce3.to_cu3_kvd", 19), ResourceKind::Link, 70},
    {std::string_view("link:ce3.from_cu3_kvd", 21), ResourceKind::Link, 71},
    {std::string_view("link:to_ce3", 11), ResourceKind::Link, 72},
    {std::string_view("link:from_ce3", 13), ResourceKind::Link, 73},
    {std::string_view("link:ce4.to_cu0_tsm", 19), ResourceKind::Link, 74},
    {std::string_view("link:ce4.from_cu0_tsm", 21), ResourceKind::Link, 75},
    {std::string_view("link:ce4.to_cu0_kvd", 19), ResourceKind::Link, 76},
    {std::string_view("link:ce4.from_cu0_kvd", 21), ResourceKind::Link, 77},
    {std::string_view("link:ce4.to_cu1_tsm", 19), ResourceKind::Link, 78},
    {std::string_view("link:ce4.from_cu1_tsm", 21), ResourceKind::Link, 79},
    {std::string_view("link:ce4.to_cu1_kvd", 19), ResourceKind::Link, 80},
    {std::string_view("link:ce4.from_cu1_kvd", 21), ResourceKind::Link, 81},
    {std::string_view("link:ce4.to_cu2_tsm", 19), ResourceKind::Link, 82},
    {std::string_view("link:ce4.from_cu2_tsm", 21), ResourceKind::Link, 83},
    {std::string_view("link:ce4.to_cu2_kvd", 19), ResourceKind::Link, 84},
    {std::string_view("link:ce4.from_cu2_kvd", 21), ResourceKind::Link, 85},
    {std::string_view("link:ce4.to_cu3_tsm", 19), ResourceKind::Link, 86},
    {std::string_view("link:ce4.from_cu3_tsm", 21), ResourceKind::Link, 87},
    {std::string_view("link:ce4.to_cu3_kvd", 19), ResourceKind::Link, 88},
    {std::string_view("link:ce4.from_cu3_kvd", 21), ResourceKind::Link, 89},
    {std::string_view("link:to_ce4", 11), ResourceKind::Link, 90},
    {std::string_view("link:from_ce4", 13), ResourceKind::Link, 91},
    {std::string_view("link:ce5.to_cu0_tsm", 19), ResourceKind::Link, 92},
    {std::string_view("link:ce5.from_cu0_tsm", 21), ResourceKind::Link, 93},
    {std::string_view("link:ce5.to_cu0_kvd", 19), ResourceKind::Link, 94},
    {std::string_view("link:ce5.from_cu0_kvd", 21), ResourceKind::Link, 95},
    {std::string_view("link:ce5.to_cu1_tsm", 19), ResourceKind::Link, 96},
    {std::string_view("link:ce5.from_cu1_tsm", 21), ResourceKind::Link, 97},
    {std::string_view("link:ce5.to_cu1_kvd", 19), ResourceKind::Link, 98},
    {std::string_view("link:ce5.from_cu1_kvd", 21), ResourceKind::Link, 99},
    {std::string_view("link:ce5.to_cu2_tsm", 19), ResourceKind::Link, 100},
    {std::string_view("link:ce5.from_cu2_tsm", 21), ResourceKind::Link, 101},
    {std::string_view("link:ce5.to_cu2_kvd", 19), ResourceKind::Link, 102},
    {std::string_view("link:ce5.from_cu2_kvd", 21), ResourceKind::Link, 103},
    {std::string_view("link:ce5.to_cu3_tsm", 19), ResourceKind::Link, 104},
    {std::string_view("link:ce5.from_cu3_tsm", 21), ResourceKind::Link, 105},
    {std::string_view("link:ce5.to_cu3_kvd", 19), ResourceKind::Link, 106},
    {std::string_view("link:ce5.from_cu3_kvd", 21), ResourceKind::Link, 107},
    {std::string_view("link:to_ce5", 11), ResourceKind::Link, 108},
    {std::string_view("link:from_ce5", 13), ResourceKind::Link, 109},
    {std::string_view("link:ce6.to_cu0_tsm", 19), ResourceKind::Link, 110},
    {std::string_view("link:ce6.from_cu0_tsm", 21), ResourceKind::Link, 111},
    {std::string_view("link:ce6.to_cu0_kvd", 19), ResourceKind::Link, 112},
    {std::string_view("link:ce6.from_cu0_kvd", 21), ResourceKind::Link, 113},
    {std::string_view("link:ce6.to_cu1_tsm", 19), ResourceKind::Link, 114},
    {std::string_view("link:ce6.from_cu1_tsm", 21), ResourceKind::Link, 115},
    {std::string_view("link:ce6.to_cu1_kvd", 19), ResourceKind::Link, 116},
    {std::string_view("link:ce6.from_cu1_kvd", 21), ResourceKind::Link, 117},
    {std::string_view("link:ce6.to_cu2_tsm", 19), ResourceKind::Link, 118},
    {std::string_view("link:ce6.from_cu2_tsm", 21), ResourceKind::Link, 119},
    {std::string_view("link:ce6.to_cu2_kvd", 19), ResourceKind::Link, 120},
    {std::string_view("link:ce6.from_cu2_kvd", 21), ResourceKind::Link, 121},
    {std::string_view("link:ce6.to_cu3_tsm", 19), ResourceKind::Link, 122},
    {std::string_view("link:ce6.from_cu3_tsm", 21), ResourceKind::Link, 123},
    {std::string_view("link:ce6.to_cu3_kvd", 19), ResourceKind::Link, 124},
    {std::string_view("link:ce6.from_cu3_kvd", 21), ResourceKind::Link, 125},
    {std::string_view("link:to_ce6", 11), ResourceKind::Link, 126},
    {std::string_view("link:from_ce6", 13), ResourceKind::Link, 127},
    {std::string_view("link:ce7.to_cu0_tsm", 19), ResourceKind::Link, 128},
    {std::string_view("link:ce7.from_cu0_tsm", 21), ResourceKind::Link, 129},
    {std::string_view("link:ce7.to_cu0_kvd", 19), ResourceKind::Link, 130},
    {std::string_view("link:ce7.from_cu0_kvd", 21), ResourceKind::Link, 131},
    {std::string_view("link:ce7.to_cu1_tsm", 19), ResourceKind::Link, 132},
    {std::string_view("link:ce7.from_cu1_tsm", 21), ResourceKind::Link, 133},
    {std::string_view("link:ce7.to_cu1_kvd", 19), ResourceKind::Link, 134},
    {std::string_view("link:ce7.from_cu1_kvd", 21), ResourceKind::Link, 135},
    {std::string_view("link:ce7.to_cu2_tsm", 19), ResourceKind::Link, 136},
    {std::string_view("link:ce7.from_cu2_tsm", 21), ResourceKind::Link, 137},
    {std::string_view("link:ce7.to_cu2_kvd", 19), ResourceKind::Link, 138},
    {std::string_view("link:ce7.from_cu2_kvd", 21), ResourceKind::Link, 139},
    {std::string_view("link:ce7.to_cu3_tsm", 19), ResourceKind::Link, 140},
    {std::string_view("link:ce7.from_cu3_tsm", 21), ResourceKind::Link, 141},
    {std::string_view("link:ce7.to_cu3_kvd", 19), ResourceKind::Link, 142},
    {std::string_view("link:ce7.from_cu3_kvd", 21), ResourceKind::Link, 143},
    {std::string_view("link:to_ce7", 11), ResourceKind::Link, 144},
    {std::string_view("link:from_ce7", 13), ResourceKind::Link, 145},
    {std::string_view("link:ce8.to_cu0_tsm", 19), ResourceKind::Link, 146},
    {std::string_view("link:ce8.from_cu0_tsm", 21), ResourceKind::Link, 147},
    {std::string_view("link:ce8.to_cu0_kvd", 19), ResourceKind::Link, 148},
    {std::string_view("link:ce8.from_cu0_kvd", 21), ResourceKind::Link, 149},
    {std::string_view("link:ce8.to_cu1_tsm", 19), ResourceKind::Link, 150},
    {std::string_view("link:ce8.from_cu1_tsm", 21), ResourceKind::Link, 151},
    {std::string_view("link:ce8.to_cu1_kvd", 19), ResourceKind::Link, 152},
    {std::string_view("link:ce8.from_cu1_kvd", 21), ResourceKind::Link, 153},
    {std::string_view("link:ce8.to_cu2_tsm", 19), ResourceKind::Link, 154},
    {std::string_view("link:ce8.from_cu2_tsm", 21), ResourceKind::Link, 155},
    {std::string_view("link:ce8.to_cu2_kvd", 19), ResourceKind::Link, 156},
    {std::string_view("link:ce8.from_cu2_kvd", 21), ResourceKind::Link, 157},
    {std::string_view("link:ce8.to_cu3_tsm", 19), ResourceKind::Link, 158},
    {std::string_view("link:ce8.from_cu3_tsm", 21), ResourceKind::Link, 159},
    {std::string_view("link:ce8.to_cu3_kvd", 19), ResourceKind::Link, 160},
    {std::string_view("link:ce8.from_cu3_kvd", 21), ResourceKind::Link, 161},
    {std::string_view("link:to_ce8", 11), ResourceKind::Link, 162},
    {std::string_view("link:from_ce8", 13), ResourceKind::Link, 163},
    {std::string_view("link:ce9.to_cu0_tsm", 19), ResourceKind::Link, 164},
    {std::string_view("link:ce9.from_cu0_tsm", 21), ResourceKind::Link, 165},
    {std::string_view("link:ce9.to_cu0_kvd", 19), ResourceKind::Link, 166},
    {std::string_view("link:ce9.from_cu0_kvd", 21), ResourceKind::Link, 167},
    {std::string_view("link:ce9.to_cu1_tsm", 19), ResourceKind::Link, 168},
    {std::string_view("link:ce9.from_cu1_tsm", 21), ResourceKind::Link, 169},
    {std::string_view("link:ce9.to_cu1_kvd", 19), ResourceKind::Link, 170},
    {std::string_view("link:ce9.from_cu1_kvd", 21), ResourceKind::Link, 171},
    {std::string_view("link:ce9.to_cu2_tsm", 19), ResourceKind::Link, 172},
    {std::string_view("link:ce9.from_cu2_tsm", 21), ResourceKind::Link, 173},
    {std::string_view("link:ce9.to_cu2_kvd", 19), ResourceKind::Link, 174},
    {std::string_view("link:ce9.from_cu2_kvd", 21), ResourceKind::Link, 175},
    {std::string_view("link:to_ce9", 11), ResourceKind::Link, 176},
    {std::string_view("link:from_ce9", 13), ResourceKind::Link, 177},
    {std::string_view("shared_link:llc_fabric", 22), ResourceKind::SharedLink, 0},
}};
constexpr std::array<std::uint32_t, 1> port_resources_0 = {{
    156,
}};
constexpr std::array<std::uint32_t, 1> port_resources_1 = {{
    157,
}};
constexpr std::array<std::uint32_t, 1> port_resources_2 = {{
    285,
}};
constexpr std::array<std::uint32_t, 1> port_resources_3 = {{
    285,
}};
constexpr std::array<std::uint32_t, 1> port_resources_4 = {{
    286,
}};
constexpr std::array<std::uint32_t, 1> port_resources_5 = {{
    286,
}};
constexpr std::array<std::uint32_t, 1> port_resources_6 = {{
    158,
}};
constexpr std::array<std::uint32_t, 1> port_resources_7 = {{
    0,
}};
constexpr std::array<std::uint32_t, 1> port_resources_8 = {{
    0,
}};
constexpr std::array<std::uint32_t, 1> port_resources_9 = {{
    1,
}};
constexpr std::array<std::uint32_t, 1> port_resources_10 = {{
    1,
}};
constexpr std::array<std::uint32_t, 1> port_resources_11 = {{
    2,
}};
constexpr std::array<std::uint32_t, 1> port_resources_12 = {{
    2,
}};
constexpr std::array<std::uint32_t, 1> port_resources_13 = {{
    3,
}};
constexpr std::array<std::uint32_t, 1> port_resources_14 = {{
    3,
}};
constexpr std::array<std::uint32_t, 1> port_resources_15 = {{
    159,
}};
constexpr std::array<std::uint32_t, 1> port_resources_16 = {{
    160,
}};
constexpr std::array<std::uint32_t, 1> port_resources_17 = {{
    161,
}};
constexpr std::array<std::uint32_t, 1> port_resources_18 = {{
    287,
}};
constexpr std::array<std::uint32_t, 1> port_resources_19 = {{
    287,
}};
constexpr std::array<std::uint32_t, 1> port_resources_20 = {{
    288,
}};
constexpr std::array<std::uint32_t, 1> port_resources_21 = {{
    288,
}};
constexpr std::array<std::uint32_t, 1> port_resources_22 = {{
    289,
}};
constexpr std::array<std::uint32_t, 1> port_resources_23 = {{
    289,
}};
constexpr std::array<std::uint32_t, 1> port_resources_24 = {{
    290,
}};
constexpr std::array<std::uint32_t, 1> port_resources_25 = {{
    290,
}};
constexpr std::array<std::uint32_t, 1> port_resources_26 = {{
    4,
}};
constexpr std::array<std::uint32_t, 1> port_resources_27 = {{
    4,
}};
constexpr std::array<std::uint32_t, 1> port_resources_28 = {{
    5,
}};
constexpr std::array<std::uint32_t, 1> port_resources_29 = {{
    5,
}};
constexpr std::array<std::uint32_t, 1> port_resources_30 = {{
    6,
}};
constexpr std::array<std::uint32_t, 1> port_resources_31 = {{
    6,
}};
constexpr std::array<std::uint32_t, 1> port_resources_32 = {{
    7,
}};
constexpr std::array<std::uint32_t, 1> port_resources_33 = {{
    7,
}};
constexpr std::array<std::uint32_t, 1> port_resources_34 = {{
    162,
}};
constexpr std::array<std::uint32_t, 1> port_resources_35 = {{
    163,
}};
constexpr std::array<std::uint32_t, 1> port_resources_36 = {{
    164,
}};
constexpr std::array<std::uint32_t, 1> port_resources_37 = {{
    291,
}};
constexpr std::array<std::uint32_t, 1> port_resources_38 = {{
    291,
}};
constexpr std::array<std::uint32_t, 1> port_resources_39 = {{
    292,
}};
constexpr std::array<std::uint32_t, 1> port_resources_40 = {{
    292,
}};
constexpr std::array<std::uint32_t, 1> port_resources_41 = {{
    293,
}};
constexpr std::array<std::uint32_t, 1> port_resources_42 = {{
    293,
}};
constexpr std::array<std::uint32_t, 1> port_resources_43 = {{
    294,
}};
constexpr std::array<std::uint32_t, 1> port_resources_44 = {{
    294,
}};
constexpr std::array<std::uint32_t, 1> port_resources_45 = {{
    8,
}};
constexpr std::array<std::uint32_t, 1> port_resources_46 = {{
    8,
}};
constexpr std::array<std::uint32_t, 1> port_resources_47 = {{
    9,
}};
constexpr std::array<std::uint32_t, 1> port_resources_48 = {{
    9,
}};
constexpr std::array<std::uint32_t, 1> port_resources_49 = {{
    10,
}};
constexpr std::array<std::uint32_t, 1> port_resources_50 = {{
    10,
}};
constexpr std::array<std::uint32_t, 1> port_resources_51 = {{
    11,
}};
constexpr std::array<std::uint32_t, 1> port_resources_52 = {{
    11,
}};
constexpr std::array<std::uint32_t, 1> port_resources_53 = {{
    165,
}};
constexpr std::array<std::uint32_t, 1> port_resources_54 = {{
    166,
}};
constexpr std::array<std::uint32_t, 1> port_resources_55 = {{
    167,
}};
constexpr std::array<std::uint32_t, 1> port_resources_56 = {{
    295,
}};
constexpr std::array<std::uint32_t, 1> port_resources_57 = {{
    295,
}};
constexpr std::array<std::uint32_t, 1> port_resources_58 = {{
    296,
}};
constexpr std::array<std::uint32_t, 1> port_resources_59 = {{
    296,
}};
constexpr std::array<std::uint32_t, 1> port_resources_60 = {{
    297,
}};
constexpr std::array<std::uint32_t, 1> port_resources_61 = {{
    297,
}};
constexpr std::array<std::uint32_t, 1> port_resources_62 = {{
    298,
}};
constexpr std::array<std::uint32_t, 1> port_resources_63 = {{
    298,
}};
constexpr std::array<std::uint32_t, 1> port_resources_64 = {{
    12,
}};
constexpr std::array<std::uint32_t, 1> port_resources_65 = {{
    12,
}};
constexpr std::array<std::uint32_t, 1> port_resources_66 = {{
    13,
}};
constexpr std::array<std::uint32_t, 1> port_resources_67 = {{
    13,
}};
constexpr std::array<std::uint32_t, 1> port_resources_68 = {{
    14,
}};
constexpr std::array<std::uint32_t, 1> port_resources_69 = {{
    14,
}};
constexpr std::array<std::uint32_t, 1> port_resources_70 = {{
    15,
}};
constexpr std::array<std::uint32_t, 1> port_resources_71 = {{
    15,
}};
constexpr std::array<std::uint32_t, 1> port_resources_72 = {{
    168,
}};
constexpr std::array<std::uint32_t, 1> port_resources_73 = {{
    169,
}};
constexpr std::array<std::uint32_t, 1> port_resources_74 = {{
    170,
}};
constexpr std::array<std::uint32_t, 1> port_resources_75 = {{
    299,
}};
constexpr std::array<std::uint32_t, 1> port_resources_76 = {{
    299,
}};
constexpr std::array<std::uint32_t, 1> port_resources_77 = {{
    300,
}};
constexpr std::array<std::uint32_t, 1> port_resources_78 = {{
    300,
}};
constexpr std::array<std::uint32_t, 1> port_resources_79 = {{
    301,
}};
constexpr std::array<std::uint32_t, 1> port_resources_80 = {{
    301,
}};
constexpr std::array<std::uint32_t, 1> port_resources_81 = {{
    302,
}};
constexpr std::array<std::uint32_t, 1> port_resources_82 = {{
    302,
}};
constexpr std::array<std::uint32_t, 1> port_resources_83 = {{
    303,
}};
constexpr std::array<std::uint32_t, 1> port_resources_84 = {{
    303,
}};
constexpr std::array<std::uint32_t, 1> port_resources_85 = {{
    304,
}};
constexpr std::array<std::uint32_t, 1> port_resources_86 = {{
    304,
}};
constexpr std::array<std::uint32_t, 1> port_resources_87 = {{
    171,
}};
constexpr std::array<std::uint32_t, 1> port_resources_88 = {{
    16,
}};
constexpr std::array<std::uint32_t, 1> port_resources_89 = {{
    16,
}};
constexpr std::array<std::uint32_t, 1> port_resources_90 = {{
    17,
}};
constexpr std::array<std::uint32_t, 1> port_resources_91 = {{
    17,
}};
constexpr std::array<std::uint32_t, 1> port_resources_92 = {{
    18,
}};
constexpr std::array<std::uint32_t, 1> port_resources_93 = {{
    18,
}};
constexpr std::array<std::uint32_t, 1> port_resources_94 = {{
    19,
}};
constexpr std::array<std::uint32_t, 1> port_resources_95 = {{
    19,
}};
constexpr std::array<std::uint32_t, 1> port_resources_96 = {{
    172,
}};
constexpr std::array<std::uint32_t, 1> port_resources_97 = {{
    173,
}};
constexpr std::array<std::uint32_t, 1> port_resources_98 = {{
    174,
}};
constexpr std::array<std::uint32_t, 1> port_resources_99 = {{
    305,
}};
constexpr std::array<std::uint32_t, 1> port_resources_100 = {{
    305,
}};
constexpr std::array<std::uint32_t, 1> port_resources_101 = {{
    306,
}};
constexpr std::array<std::uint32_t, 1> port_resources_102 = {{
    306,
}};
constexpr std::array<std::uint32_t, 1> port_resources_103 = {{
    307,
}};
constexpr std::array<std::uint32_t, 1> port_resources_104 = {{
    307,
}};
constexpr std::array<std::uint32_t, 1> port_resources_105 = {{
    308,
}};
constexpr std::array<std::uint32_t, 1> port_resources_106 = {{
    308,
}};
constexpr std::array<std::uint32_t, 1> port_resources_107 = {{
    20,
}};
constexpr std::array<std::uint32_t, 1> port_resources_108 = {{
    20,
}};
constexpr std::array<std::uint32_t, 1> port_resources_109 = {{
    21,
}};
constexpr std::array<std::uint32_t, 1> port_resources_110 = {{
    21,
}};
constexpr std::array<std::uint32_t, 1> port_resources_111 = {{
    22,
}};
constexpr std::array<std::uint32_t, 1> port_resources_112 = {{
    22,
}};
constexpr std::array<std::uint32_t, 1> port_resources_113 = {{
    23,
}};
constexpr std::array<std::uint32_t, 1> port_resources_114 = {{
    23,
}};
constexpr std::array<std::uint32_t, 1> port_resources_115 = {{
    175,
}};
constexpr std::array<std::uint32_t, 1> port_resources_116 = {{
    176,
}};
constexpr std::array<std::uint32_t, 1> port_resources_117 = {{
    177,
}};
constexpr std::array<std::uint32_t, 1> port_resources_118 = {{
    309,
}};
constexpr std::array<std::uint32_t, 1> port_resources_119 = {{
    309,
}};
constexpr std::array<std::uint32_t, 1> port_resources_120 = {{
    310,
}};
constexpr std::array<std::uint32_t, 1> port_resources_121 = {{
    310,
}};
constexpr std::array<std::uint32_t, 1> port_resources_122 = {{
    311,
}};
constexpr std::array<std::uint32_t, 1> port_resources_123 = {{
    311,
}};
constexpr std::array<std::uint32_t, 1> port_resources_124 = {{
    312,
}};
constexpr std::array<std::uint32_t, 1> port_resources_125 = {{
    312,
}};
constexpr std::array<std::uint32_t, 1> port_resources_126 = {{
    24,
}};
constexpr std::array<std::uint32_t, 1> port_resources_127 = {{
    24,
}};
constexpr std::array<std::uint32_t, 1> port_resources_128 = {{
    25,
}};
constexpr std::array<std::uint32_t, 1> port_resources_129 = {{
    25,
}};
constexpr std::array<std::uint32_t, 1> port_resources_130 = {{
    26,
}};
constexpr std::array<std::uint32_t, 1> port_resources_131 = {{
    26,
}};
constexpr std::array<std::uint32_t, 1> port_resources_132 = {{
    27,
}};
constexpr std::array<std::uint32_t, 1> port_resources_133 = {{
    27,
}};
constexpr std::array<std::uint32_t, 1> port_resources_134 = {{
    178,
}};
constexpr std::array<std::uint32_t, 1> port_resources_135 = {{
    179,
}};
constexpr std::array<std::uint32_t, 1> port_resources_136 = {{
    180,
}};
constexpr std::array<std::uint32_t, 1> port_resources_137 = {{
    313,
}};
constexpr std::array<std::uint32_t, 1> port_resources_138 = {{
    313,
}};
constexpr std::array<std::uint32_t, 1> port_resources_139 = {{
    314,
}};
constexpr std::array<std::uint32_t, 1> port_resources_140 = {{
    314,
}};
constexpr std::array<std::uint32_t, 1> port_resources_141 = {{
    315,
}};
constexpr std::array<std::uint32_t, 1> port_resources_142 = {{
    315,
}};
constexpr std::array<std::uint32_t, 1> port_resources_143 = {{
    316,
}};
constexpr std::array<std::uint32_t, 1> port_resources_144 = {{
    316,
}};
constexpr std::array<std::uint32_t, 1> port_resources_145 = {{
    28,
}};
constexpr std::array<std::uint32_t, 1> port_resources_146 = {{
    28,
}};
constexpr std::array<std::uint32_t, 1> port_resources_147 = {{
    29,
}};
constexpr std::array<std::uint32_t, 1> port_resources_148 = {{
    29,
}};
constexpr std::array<std::uint32_t, 1> port_resources_149 = {{
    30,
}};
constexpr std::array<std::uint32_t, 1> port_resources_150 = {{
    30,
}};
constexpr std::array<std::uint32_t, 1> port_resources_151 = {{
    31,
}};
constexpr std::array<std::uint32_t, 1> port_resources_152 = {{
    31,
}};
constexpr std::array<std::uint32_t, 1> port_resources_153 = {{
    181,
}};
constexpr std::array<std::uint32_t, 1> port_resources_154 = {{
    182,
}};
constexpr std::array<std::uint32_t, 1> port_resources_155 = {{
    183,
}};
constexpr std::array<std::uint32_t, 1> port_resources_156 = {{
    317,
}};
constexpr std::array<std::uint32_t, 1> port_resources_157 = {{
    317,
}};
constexpr std::array<std::uint32_t, 1> port_resources_158 = {{
    318,
}};
constexpr std::array<std::uint32_t, 1> port_resources_159 = {{
    318,
}};
constexpr std::array<std::uint32_t, 1> port_resources_160 = {{
    319,
}};
constexpr std::array<std::uint32_t, 1> port_resources_161 = {{
    319,
}};
constexpr std::array<std::uint32_t, 1> port_resources_162 = {{
    320,
}};
constexpr std::array<std::uint32_t, 1> port_resources_163 = {{
    320,
}};
constexpr std::array<std::uint32_t, 1> port_resources_164 = {{
    321,
}};
constexpr std::array<std::uint32_t, 1> port_resources_165 = {{
    321,
}};
constexpr std::array<std::uint32_t, 1> port_resources_166 = {{
    322,
}};
constexpr std::array<std::uint32_t, 1> port_resources_167 = {{
    322,
}};
constexpr std::array<std::uint32_t, 1> port_resources_168 = {{
    184,
}};
constexpr std::array<std::uint32_t, 1> port_resources_169 = {{
    32,
}};
constexpr std::array<std::uint32_t, 1> port_resources_170 = {{
    32,
}};
constexpr std::array<std::uint32_t, 1> port_resources_171 = {{
    33,
}};
constexpr std::array<std::uint32_t, 1> port_resources_172 = {{
    33,
}};
constexpr std::array<std::uint32_t, 1> port_resources_173 = {{
    34,
}};
constexpr std::array<std::uint32_t, 1> port_resources_174 = {{
    34,
}};
constexpr std::array<std::uint32_t, 1> port_resources_175 = {{
    35,
}};
constexpr std::array<std::uint32_t, 1> port_resources_176 = {{
    35,
}};
constexpr std::array<std::uint32_t, 1> port_resources_177 = {{
    185,
}};
constexpr std::array<std::uint32_t, 1> port_resources_178 = {{
    186,
}};
constexpr std::array<std::uint32_t, 1> port_resources_179 = {{
    187,
}};
constexpr std::array<std::uint32_t, 1> port_resources_180 = {{
    323,
}};
constexpr std::array<std::uint32_t, 1> port_resources_181 = {{
    323,
}};
constexpr std::array<std::uint32_t, 1> port_resources_182 = {{
    324,
}};
constexpr std::array<std::uint32_t, 1> port_resources_183 = {{
    324,
}};
constexpr std::array<std::uint32_t, 1> port_resources_184 = {{
    325,
}};
constexpr std::array<std::uint32_t, 1> port_resources_185 = {{
    325,
}};
constexpr std::array<std::uint32_t, 1> port_resources_186 = {{
    326,
}};
constexpr std::array<std::uint32_t, 1> port_resources_187 = {{
    326,
}};
constexpr std::array<std::uint32_t, 1> port_resources_188 = {{
    36,
}};
constexpr std::array<std::uint32_t, 1> port_resources_189 = {{
    36,
}};
constexpr std::array<std::uint32_t, 1> port_resources_190 = {{
    37,
}};
constexpr std::array<std::uint32_t, 1> port_resources_191 = {{
    37,
}};
constexpr std::array<std::uint32_t, 1> port_resources_192 = {{
    38,
}};
constexpr std::array<std::uint32_t, 1> port_resources_193 = {{
    38,
}};
constexpr std::array<std::uint32_t, 1> port_resources_194 = {{
    39,
}};
constexpr std::array<std::uint32_t, 1> port_resources_195 = {{
    39,
}};
constexpr std::array<std::uint32_t, 1> port_resources_196 = {{
    188,
}};
constexpr std::array<std::uint32_t, 1> port_resources_197 = {{
    189,
}};
constexpr std::array<std::uint32_t, 1> port_resources_198 = {{
    190,
}};
constexpr std::array<std::uint32_t, 1> port_resources_199 = {{
    327,
}};
constexpr std::array<std::uint32_t, 1> port_resources_200 = {{
    327,
}};
constexpr std::array<std::uint32_t, 1> port_resources_201 = {{
    328,
}};
constexpr std::array<std::uint32_t, 1> port_resources_202 = {{
    328,
}};
constexpr std::array<std::uint32_t, 1> port_resources_203 = {{
    329,
}};
constexpr std::array<std::uint32_t, 1> port_resources_204 = {{
    329,
}};
constexpr std::array<std::uint32_t, 1> port_resources_205 = {{
    330,
}};
constexpr std::array<std::uint32_t, 1> port_resources_206 = {{
    330,
}};
constexpr std::array<std::uint32_t, 1> port_resources_207 = {{
    40,
}};
constexpr std::array<std::uint32_t, 1> port_resources_208 = {{
    40,
}};
constexpr std::array<std::uint32_t, 1> port_resources_209 = {{
    41,
}};
constexpr std::array<std::uint32_t, 1> port_resources_210 = {{
    41,
}};
constexpr std::array<std::uint32_t, 1> port_resources_211 = {{
    42,
}};
constexpr std::array<std::uint32_t, 1> port_resources_212 = {{
    42,
}};
constexpr std::array<std::uint32_t, 1> port_resources_213 = {{
    43,
}};
constexpr std::array<std::uint32_t, 1> port_resources_214 = {{
    43,
}};
constexpr std::array<std::uint32_t, 1> port_resources_215 = {{
    191,
}};
constexpr std::array<std::uint32_t, 1> port_resources_216 = {{
    192,
}};
constexpr std::array<std::uint32_t, 1> port_resources_217 = {{
    193,
}};
constexpr std::array<std::uint32_t, 1> port_resources_218 = {{
    331,
}};
constexpr std::array<std::uint32_t, 1> port_resources_219 = {{
    331,
}};
constexpr std::array<std::uint32_t, 1> port_resources_220 = {{
    332,
}};
constexpr std::array<std::uint32_t, 1> port_resources_221 = {{
    332,
}};
constexpr std::array<std::uint32_t, 1> port_resources_222 = {{
    333,
}};
constexpr std::array<std::uint32_t, 1> port_resources_223 = {{
    333,
}};
constexpr std::array<std::uint32_t, 1> port_resources_224 = {{
    334,
}};
constexpr std::array<std::uint32_t, 1> port_resources_225 = {{
    334,
}};
constexpr std::array<std::uint32_t, 1> port_resources_226 = {{
    44,
}};
constexpr std::array<std::uint32_t, 1> port_resources_227 = {{
    44,
}};
constexpr std::array<std::uint32_t, 1> port_resources_228 = {{
    45,
}};
constexpr std::array<std::uint32_t, 1> port_resources_229 = {{
    45,
}};
constexpr std::array<std::uint32_t, 1> port_resources_230 = {{
    46,
}};
constexpr std::array<std::uint32_t, 1> port_resources_231 = {{
    46,
}};
constexpr std::array<std::uint32_t, 1> port_resources_232 = {{
    47,
}};
constexpr std::array<std::uint32_t, 1> port_resources_233 = {{
    47,
}};
constexpr std::array<std::uint32_t, 1> port_resources_234 = {{
    194,
}};
constexpr std::array<std::uint32_t, 1> port_resources_235 = {{
    195,
}};
constexpr std::array<std::uint32_t, 1> port_resources_236 = {{
    196,
}};
constexpr std::array<std::uint32_t, 1> port_resources_237 = {{
    335,
}};
constexpr std::array<std::uint32_t, 1> port_resources_238 = {{
    335,
}};
constexpr std::array<std::uint32_t, 1> port_resources_239 = {{
    336,
}};
constexpr std::array<std::uint32_t, 1> port_resources_240 = {{
    336,
}};
constexpr std::array<std::uint32_t, 1> port_resources_241 = {{
    337,
}};
constexpr std::array<std::uint32_t, 1> port_resources_242 = {{
    337,
}};
constexpr std::array<std::uint32_t, 1> port_resources_243 = {{
    338,
}};
constexpr std::array<std::uint32_t, 1> port_resources_244 = {{
    338,
}};
constexpr std::array<std::uint32_t, 1> port_resources_245 = {{
    339,
}};
constexpr std::array<std::uint32_t, 1> port_resources_246 = {{
    339,
}};
constexpr std::array<std::uint32_t, 1> port_resources_247 = {{
    340,
}};
constexpr std::array<std::uint32_t, 1> port_resources_248 = {{
    340,
}};
constexpr std::array<std::uint32_t, 1> port_resources_249 = {{
    197,
}};
constexpr std::array<std::uint32_t, 1> port_resources_250 = {{
    48,
}};
constexpr std::array<std::uint32_t, 1> port_resources_251 = {{
    48,
}};
constexpr std::array<std::uint32_t, 1> port_resources_252 = {{
    49,
}};
constexpr std::array<std::uint32_t, 1> port_resources_253 = {{
    49,
}};
constexpr std::array<std::uint32_t, 1> port_resources_254 = {{
    50,
}};
constexpr std::array<std::uint32_t, 1> port_resources_255 = {{
    50,
}};
constexpr std::array<std::uint32_t, 1> port_resources_256 = {{
    51,
}};
constexpr std::array<std::uint32_t, 1> port_resources_257 = {{
    51,
}};
constexpr std::array<std::uint32_t, 1> port_resources_258 = {{
    198,
}};
constexpr std::array<std::uint32_t, 1> port_resources_259 = {{
    199,
}};
constexpr std::array<std::uint32_t, 1> port_resources_260 = {{
    200,
}};
constexpr std::array<std::uint32_t, 1> port_resources_261 = {{
    341,
}};
constexpr std::array<std::uint32_t, 1> port_resources_262 = {{
    341,
}};
constexpr std::array<std::uint32_t, 1> port_resources_263 = {{
    342,
}};
constexpr std::array<std::uint32_t, 1> port_resources_264 = {{
    342,
}};
constexpr std::array<std::uint32_t, 1> port_resources_265 = {{
    343,
}};
constexpr std::array<std::uint32_t, 1> port_resources_266 = {{
    343,
}};
constexpr std::array<std::uint32_t, 1> port_resources_267 = {{
    344,
}};
constexpr std::array<std::uint32_t, 1> port_resources_268 = {{
    344,
}};
constexpr std::array<std::uint32_t, 1> port_resources_269 = {{
    52,
}};
constexpr std::array<std::uint32_t, 1> port_resources_270 = {{
    52,
}};
constexpr std::array<std::uint32_t, 1> port_resources_271 = {{
    53,
}};
constexpr std::array<std::uint32_t, 1> port_resources_272 = {{
    53,
}};
constexpr std::array<std::uint32_t, 1> port_resources_273 = {{
    54,
}};
constexpr std::array<std::uint32_t, 1> port_resources_274 = {{
    54,
}};
constexpr std::array<std::uint32_t, 1> port_resources_275 = {{
    55,
}};
constexpr std::array<std::uint32_t, 1> port_resources_276 = {{
    55,
}};
constexpr std::array<std::uint32_t, 1> port_resources_277 = {{
    201,
}};
constexpr std::array<std::uint32_t, 1> port_resources_278 = {{
    202,
}};
constexpr std::array<std::uint32_t, 1> port_resources_279 = {{
    203,
}};
constexpr std::array<std::uint32_t, 1> port_resources_280 = {{
    345,
}};
constexpr std::array<std::uint32_t, 1> port_resources_281 = {{
    345,
}};
constexpr std::array<std::uint32_t, 1> port_resources_282 = {{
    346,
}};
constexpr std::array<std::uint32_t, 1> port_resources_283 = {{
    346,
}};
constexpr std::array<std::uint32_t, 1> port_resources_284 = {{
    347,
}};
constexpr std::array<std::uint32_t, 1> port_resources_285 = {{
    347,
}};
constexpr std::array<std::uint32_t, 1> port_resources_286 = {{
    348,
}};
constexpr std::array<std::uint32_t, 1> port_resources_287 = {{
    348,
}};
constexpr std::array<std::uint32_t, 1> port_resources_288 = {{
    56,
}};
constexpr std::array<std::uint32_t, 1> port_resources_289 = {{
    56,
}};
constexpr std::array<std::uint32_t, 1> port_resources_290 = {{
    57,
}};
constexpr std::array<std::uint32_t, 1> port_resources_291 = {{
    57,
}};
constexpr std::array<std::uint32_t, 1> port_resources_292 = {{
    58,
}};
constexpr std::array<std::uint32_t, 1> port_resources_293 = {{
    58,
}};
constexpr std::array<std::uint32_t, 1> port_resources_294 = {{
    59,
}};
constexpr std::array<std::uint32_t, 1> port_resources_295 = {{
    59,
}};
constexpr std::array<std::uint32_t, 1> port_resources_296 = {{
    204,
}};
constexpr std::array<std::uint32_t, 1> port_resources_297 = {{
    205,
}};
constexpr std::array<std::uint32_t, 1> port_resources_298 = {{
    206,
}};
constexpr std::array<std::uint32_t, 1> port_resources_299 = {{
    349,
}};
constexpr std::array<std::uint32_t, 1> port_resources_300 = {{
    349,
}};
constexpr std::array<std::uint32_t, 1> port_resources_301 = {{
    350,
}};
constexpr std::array<std::uint32_t, 1> port_resources_302 = {{
    350,
}};
constexpr std::array<std::uint32_t, 1> port_resources_303 = {{
    351,
}};
constexpr std::array<std::uint32_t, 1> port_resources_304 = {{
    351,
}};
constexpr std::array<std::uint32_t, 1> port_resources_305 = {{
    352,
}};
constexpr std::array<std::uint32_t, 1> port_resources_306 = {{
    352,
}};
constexpr std::array<std::uint32_t, 1> port_resources_307 = {{
    60,
}};
constexpr std::array<std::uint32_t, 1> port_resources_308 = {{
    60,
}};
constexpr std::array<std::uint32_t, 1> port_resources_309 = {{
    61,
}};
constexpr std::array<std::uint32_t, 1> port_resources_310 = {{
    61,
}};
constexpr std::array<std::uint32_t, 1> port_resources_311 = {{
    62,
}};
constexpr std::array<std::uint32_t, 1> port_resources_312 = {{
    62,
}};
constexpr std::array<std::uint32_t, 1> port_resources_313 = {{
    63,
}};
constexpr std::array<std::uint32_t, 1> port_resources_314 = {{
    63,
}};
constexpr std::array<std::uint32_t, 1> port_resources_315 = {{
    207,
}};
constexpr std::array<std::uint32_t, 1> port_resources_316 = {{
    208,
}};
constexpr std::array<std::uint32_t, 1> port_resources_317 = {{
    209,
}};
constexpr std::array<std::uint32_t, 1> port_resources_318 = {{
    353,
}};
constexpr std::array<std::uint32_t, 1> port_resources_319 = {{
    353,
}};
constexpr std::array<std::uint32_t, 1> port_resources_320 = {{
    354,
}};
constexpr std::array<std::uint32_t, 1> port_resources_321 = {{
    354,
}};
constexpr std::array<std::uint32_t, 1> port_resources_322 = {{
    355,
}};
constexpr std::array<std::uint32_t, 1> port_resources_323 = {{
    355,
}};
constexpr std::array<std::uint32_t, 1> port_resources_324 = {{
    356,
}};
constexpr std::array<std::uint32_t, 1> port_resources_325 = {{
    356,
}};
constexpr std::array<std::uint32_t, 1> port_resources_326 = {{
    357,
}};
constexpr std::array<std::uint32_t, 1> port_resources_327 = {{
    357,
}};
constexpr std::array<std::uint32_t, 1> port_resources_328 = {{
    358,
}};
constexpr std::array<std::uint32_t, 1> port_resources_329 = {{
    358,
}};
constexpr std::array<std::uint32_t, 1> port_resources_330 = {{
    210,
}};
constexpr std::array<std::uint32_t, 1> port_resources_331 = {{
    64,
}};
constexpr std::array<std::uint32_t, 1> port_resources_332 = {{
    64,
}};
constexpr std::array<std::uint32_t, 1> port_resources_333 = {{
    65,
}};
constexpr std::array<std::uint32_t, 1> port_resources_334 = {{
    65,
}};
constexpr std::array<std::uint32_t, 1> port_resources_335 = {{
    66,
}};
constexpr std::array<std::uint32_t, 1> port_resources_336 = {{
    66,
}};
constexpr std::array<std::uint32_t, 1> port_resources_337 = {{
    67,
}};
constexpr std::array<std::uint32_t, 1> port_resources_338 = {{
    67,
}};
constexpr std::array<std::uint32_t, 1> port_resources_339 = {{
    211,
}};
constexpr std::array<std::uint32_t, 1> port_resources_340 = {{
    212,
}};
constexpr std::array<std::uint32_t, 1> port_resources_341 = {{
    213,
}};
constexpr std::array<std::uint32_t, 1> port_resources_342 = {{
    359,
}};
constexpr std::array<std::uint32_t, 1> port_resources_343 = {{
    359,
}};
constexpr std::array<std::uint32_t, 1> port_resources_344 = {{
    360,
}};
constexpr std::array<std::uint32_t, 1> port_resources_345 = {{
    360,
}};
constexpr std::array<std::uint32_t, 1> port_resources_346 = {{
    361,
}};
constexpr std::array<std::uint32_t, 1> port_resources_347 = {{
    361,
}};
constexpr std::array<std::uint32_t, 1> port_resources_348 = {{
    362,
}};
constexpr std::array<std::uint32_t, 1> port_resources_349 = {{
    362,
}};
constexpr std::array<std::uint32_t, 1> port_resources_350 = {{
    68,
}};
constexpr std::array<std::uint32_t, 1> port_resources_351 = {{
    68,
}};
constexpr std::array<std::uint32_t, 1> port_resources_352 = {{
    69,
}};
constexpr std::array<std::uint32_t, 1> port_resources_353 = {{
    69,
}};
constexpr std::array<std::uint32_t, 1> port_resources_354 = {{
    70,
}};
constexpr std::array<std::uint32_t, 1> port_resources_355 = {{
    70,
}};
constexpr std::array<std::uint32_t, 1> port_resources_356 = {{
    71,
}};
constexpr std::array<std::uint32_t, 1> port_resources_357 = {{
    71,
}};
constexpr std::array<std::uint32_t, 1> port_resources_358 = {{
    214,
}};
constexpr std::array<std::uint32_t, 1> port_resources_359 = {{
    215,
}};
constexpr std::array<std::uint32_t, 1> port_resources_360 = {{
    216,
}};
constexpr std::array<std::uint32_t, 1> port_resources_361 = {{
    363,
}};
constexpr std::array<std::uint32_t, 1> port_resources_362 = {{
    363,
}};
constexpr std::array<std::uint32_t, 1> port_resources_363 = {{
    364,
}};
constexpr std::array<std::uint32_t, 1> port_resources_364 = {{
    364,
}};
constexpr std::array<std::uint32_t, 1> port_resources_365 = {{
    365,
}};
constexpr std::array<std::uint32_t, 1> port_resources_366 = {{
    365,
}};
constexpr std::array<std::uint32_t, 1> port_resources_367 = {{
    366,
}};
constexpr std::array<std::uint32_t, 1> port_resources_368 = {{
    366,
}};
constexpr std::array<std::uint32_t, 1> port_resources_369 = {{
    72,
}};
constexpr std::array<std::uint32_t, 1> port_resources_370 = {{
    72,
}};
constexpr std::array<std::uint32_t, 1> port_resources_371 = {{
    73,
}};
constexpr std::array<std::uint32_t, 1> port_resources_372 = {{
    73,
}};
constexpr std::array<std::uint32_t, 1> port_resources_373 = {{
    74,
}};
constexpr std::array<std::uint32_t, 1> port_resources_374 = {{
    74,
}};
constexpr std::array<std::uint32_t, 1> port_resources_375 = {{
    75,
}};
constexpr std::array<std::uint32_t, 1> port_resources_376 = {{
    75,
}};
constexpr std::array<std::uint32_t, 1> port_resources_377 = {{
    217,
}};
constexpr std::array<std::uint32_t, 1> port_resources_378 = {{
    218,
}};
constexpr std::array<std::uint32_t, 1> port_resources_379 = {{
    219,
}};
constexpr std::array<std::uint32_t, 1> port_resources_380 = {{
    367,
}};
constexpr std::array<std::uint32_t, 1> port_resources_381 = {{
    367,
}};
constexpr std::array<std::uint32_t, 1> port_resources_382 = {{
    368,
}};
constexpr std::array<std::uint32_t, 1> port_resources_383 = {{
    368,
}};
constexpr std::array<std::uint32_t, 1> port_resources_384 = {{
    369,
}};
constexpr std::array<std::uint32_t, 1> port_resources_385 = {{
    369,
}};
constexpr std::array<std::uint32_t, 1> port_resources_386 = {{
    370,
}};
constexpr std::array<std::uint32_t, 1> port_resources_387 = {{
    370,
}};
constexpr std::array<std::uint32_t, 1> port_resources_388 = {{
    76,
}};
constexpr std::array<std::uint32_t, 1> port_resources_389 = {{
    76,
}};
constexpr std::array<std::uint32_t, 1> port_resources_390 = {{
    77,
}};
constexpr std::array<std::uint32_t, 1> port_resources_391 = {{
    77,
}};
constexpr std::array<std::uint32_t, 1> port_resources_392 = {{
    78,
}};
constexpr std::array<std::uint32_t, 1> port_resources_393 = {{
    78,
}};
constexpr std::array<std::uint32_t, 1> port_resources_394 = {{
    79,
}};
constexpr std::array<std::uint32_t, 1> port_resources_395 = {{
    79,
}};
constexpr std::array<std::uint32_t, 1> port_resources_396 = {{
    220,
}};
constexpr std::array<std::uint32_t, 1> port_resources_397 = {{
    221,
}};
constexpr std::array<std::uint32_t, 1> port_resources_398 = {{
    222,
}};
constexpr std::array<std::uint32_t, 1> port_resources_399 = {{
    371,
}};
constexpr std::array<std::uint32_t, 1> port_resources_400 = {{
    371,
}};
constexpr std::array<std::uint32_t, 1> port_resources_401 = {{
    372,
}};
constexpr std::array<std::uint32_t, 1> port_resources_402 = {{
    372,
}};
constexpr std::array<std::uint32_t, 1> port_resources_403 = {{
    373,
}};
constexpr std::array<std::uint32_t, 1> port_resources_404 = {{
    373,
}};
constexpr std::array<std::uint32_t, 1> port_resources_405 = {{
    374,
}};
constexpr std::array<std::uint32_t, 1> port_resources_406 = {{
    374,
}};
constexpr std::array<std::uint32_t, 1> port_resources_407 = {{
    375,
}};
constexpr std::array<std::uint32_t, 1> port_resources_408 = {{
    375,
}};
constexpr std::array<std::uint32_t, 1> port_resources_409 = {{
    376,
}};
constexpr std::array<std::uint32_t, 1> port_resources_410 = {{
    376,
}};
constexpr std::array<std::uint32_t, 1> port_resources_411 = {{
    223,
}};
constexpr std::array<std::uint32_t, 1> port_resources_412 = {{
    80,
}};
constexpr std::array<std::uint32_t, 1> port_resources_413 = {{
    80,
}};
constexpr std::array<std::uint32_t, 1> port_resources_414 = {{
    81,
}};
constexpr std::array<std::uint32_t, 1> port_resources_415 = {{
    81,
}};
constexpr std::array<std::uint32_t, 1> port_resources_416 = {{
    82,
}};
constexpr std::array<std::uint32_t, 1> port_resources_417 = {{
    82,
}};
constexpr std::array<std::uint32_t, 1> port_resources_418 = {{
    83,
}};
constexpr std::array<std::uint32_t, 1> port_resources_419 = {{
    83,
}};
constexpr std::array<std::uint32_t, 1> port_resources_420 = {{
    224,
}};
constexpr std::array<std::uint32_t, 1> port_resources_421 = {{
    225,
}};
constexpr std::array<std::uint32_t, 1> port_resources_422 = {{
    226,
}};
constexpr std::array<std::uint32_t, 1> port_resources_423 = {{
    377,
}};
constexpr std::array<std::uint32_t, 1> port_resources_424 = {{
    377,
}};
constexpr std::array<std::uint32_t, 1> port_resources_425 = {{
    378,
}};
constexpr std::array<std::uint32_t, 1> port_resources_426 = {{
    378,
}};
constexpr std::array<std::uint32_t, 1> port_resources_427 = {{
    379,
}};
constexpr std::array<std::uint32_t, 1> port_resources_428 = {{
    379,
}};
constexpr std::array<std::uint32_t, 1> port_resources_429 = {{
    380,
}};
constexpr std::array<std::uint32_t, 1> port_resources_430 = {{
    380,
}};
constexpr std::array<std::uint32_t, 1> port_resources_431 = {{
    84,
}};
constexpr std::array<std::uint32_t, 1> port_resources_432 = {{
    84,
}};
constexpr std::array<std::uint32_t, 1> port_resources_433 = {{
    85,
}};
constexpr std::array<std::uint32_t, 1> port_resources_434 = {{
    85,
}};
constexpr std::array<std::uint32_t, 1> port_resources_435 = {{
    86,
}};
constexpr std::array<std::uint32_t, 1> port_resources_436 = {{
    86,
}};
constexpr std::array<std::uint32_t, 1> port_resources_437 = {{
    87,
}};
constexpr std::array<std::uint32_t, 1> port_resources_438 = {{
    87,
}};
constexpr std::array<std::uint32_t, 1> port_resources_439 = {{
    227,
}};
constexpr std::array<std::uint32_t, 1> port_resources_440 = {{
    228,
}};
constexpr std::array<std::uint32_t, 1> port_resources_441 = {{
    229,
}};
constexpr std::array<std::uint32_t, 1> port_resources_442 = {{
    381,
}};
constexpr std::array<std::uint32_t, 1> port_resources_443 = {{
    381,
}};
constexpr std::array<std::uint32_t, 1> port_resources_444 = {{
    382,
}};
constexpr std::array<std::uint32_t, 1> port_resources_445 = {{
    382,
}};
constexpr std::array<std::uint32_t, 1> port_resources_446 = {{
    383,
}};
constexpr std::array<std::uint32_t, 1> port_resources_447 = {{
    383,
}};
constexpr std::array<std::uint32_t, 1> port_resources_448 = {{
    384,
}};
constexpr std::array<std::uint32_t, 1> port_resources_449 = {{
    384,
}};
constexpr std::array<std::uint32_t, 1> port_resources_450 = {{
    88,
}};
constexpr std::array<std::uint32_t, 1> port_resources_451 = {{
    88,
}};
constexpr std::array<std::uint32_t, 1> port_resources_452 = {{
    89,
}};
constexpr std::array<std::uint32_t, 1> port_resources_453 = {{
    89,
}};
constexpr std::array<std::uint32_t, 1> port_resources_454 = {{
    90,
}};
constexpr std::array<std::uint32_t, 1> port_resources_455 = {{
    90,
}};
constexpr std::array<std::uint32_t, 1> port_resources_456 = {{
    91,
}};
constexpr std::array<std::uint32_t, 1> port_resources_457 = {{
    91,
}};
constexpr std::array<std::uint32_t, 1> port_resources_458 = {{
    230,
}};
constexpr std::array<std::uint32_t, 1> port_resources_459 = {{
    231,
}};
constexpr std::array<std::uint32_t, 1> port_resources_460 = {{
    232,
}};
constexpr std::array<std::uint32_t, 1> port_resources_461 = {{
    385,
}};
constexpr std::array<std::uint32_t, 1> port_resources_462 = {{
    385,
}};
constexpr std::array<std::uint32_t, 1> port_resources_463 = {{
    386,
}};
constexpr std::array<std::uint32_t, 1> port_resources_464 = {{
    386,
}};
constexpr std::array<std::uint32_t, 1> port_resources_465 = {{
    387,
}};
constexpr std::array<std::uint32_t, 1> port_resources_466 = {{
    387,
}};
constexpr std::array<std::uint32_t, 1> port_resources_467 = {{
    388,
}};
constexpr std::array<std::uint32_t, 1> port_resources_468 = {{
    388,
}};
constexpr std::array<std::uint32_t, 1> port_resources_469 = {{
    92,
}};
constexpr std::array<std::uint32_t, 1> port_resources_470 = {{
    92,
}};
constexpr std::array<std::uint32_t, 1> port_resources_471 = {{
    93,
}};
constexpr std::array<std::uint32_t, 1> port_resources_472 = {{
    93,
}};
constexpr std::array<std::uint32_t, 1> port_resources_473 = {{
    94,
}};
constexpr std::array<std::uint32_t, 1> port_resources_474 = {{
    94,
}};
constexpr std::array<std::uint32_t, 1> port_resources_475 = {{
    95,
}};
constexpr std::array<std::uint32_t, 1> port_resources_476 = {{
    95,
}};
constexpr std::array<std::uint32_t, 1> port_resources_477 = {{
    233,
}};
constexpr std::array<std::uint32_t, 1> port_resources_478 = {{
    234,
}};
constexpr std::array<std::uint32_t, 1> port_resources_479 = {{
    235,
}};
constexpr std::array<std::uint32_t, 1> port_resources_480 = {{
    389,
}};
constexpr std::array<std::uint32_t, 1> port_resources_481 = {{
    389,
}};
constexpr std::array<std::uint32_t, 1> port_resources_482 = {{
    390,
}};
constexpr std::array<std::uint32_t, 1> port_resources_483 = {{
    390,
}};
constexpr std::array<std::uint32_t, 1> port_resources_484 = {{
    391,
}};
constexpr std::array<std::uint32_t, 1> port_resources_485 = {{
    391,
}};
constexpr std::array<std::uint32_t, 1> port_resources_486 = {{
    392,
}};
constexpr std::array<std::uint32_t, 1> port_resources_487 = {{
    392,
}};
constexpr std::array<std::uint32_t, 1> port_resources_488 = {{
    393,
}};
constexpr std::array<std::uint32_t, 1> port_resources_489 = {{
    393,
}};
constexpr std::array<std::uint32_t, 1> port_resources_490 = {{
    394,
}};
constexpr std::array<std::uint32_t, 1> port_resources_491 = {{
    394,
}};
constexpr std::array<std::uint32_t, 1> port_resources_492 = {{
    236,
}};
constexpr std::array<std::uint32_t, 1> port_resources_493 = {{
    96,
}};
constexpr std::array<std::uint32_t, 1> port_resources_494 = {{
    96,
}};
constexpr std::array<std::uint32_t, 1> port_resources_495 = {{
    97,
}};
constexpr std::array<std::uint32_t, 1> port_resources_496 = {{
    97,
}};
constexpr std::array<std::uint32_t, 1> port_resources_497 = {{
    98,
}};
constexpr std::array<std::uint32_t, 1> port_resources_498 = {{
    98,
}};
constexpr std::array<std::uint32_t, 1> port_resources_499 = {{
    99,
}};
constexpr std::array<std::uint32_t, 1> port_resources_500 = {{
    99,
}};
constexpr std::array<std::uint32_t, 1> port_resources_501 = {{
    237,
}};
constexpr std::array<std::uint32_t, 1> port_resources_502 = {{
    238,
}};
constexpr std::array<std::uint32_t, 1> port_resources_503 = {{
    239,
}};
constexpr std::array<std::uint32_t, 1> port_resources_504 = {{
    395,
}};
constexpr std::array<std::uint32_t, 1> port_resources_505 = {{
    395,
}};
constexpr std::array<std::uint32_t, 1> port_resources_506 = {{
    396,
}};
constexpr std::array<std::uint32_t, 1> port_resources_507 = {{
    396,
}};
constexpr std::array<std::uint32_t, 1> port_resources_508 = {{
    397,
}};
constexpr std::array<std::uint32_t, 1> port_resources_509 = {{
    397,
}};
constexpr std::array<std::uint32_t, 1> port_resources_510 = {{
    398,
}};
constexpr std::array<std::uint32_t, 1> port_resources_511 = {{
    398,
}};
constexpr std::array<std::uint32_t, 1> port_resources_512 = {{
    100,
}};
constexpr std::array<std::uint32_t, 1> port_resources_513 = {{
    100,
}};
constexpr std::array<std::uint32_t, 1> port_resources_514 = {{
    101,
}};
constexpr std::array<std::uint32_t, 1> port_resources_515 = {{
    101,
}};
constexpr std::array<std::uint32_t, 1> port_resources_516 = {{
    102,
}};
constexpr std::array<std::uint32_t, 1> port_resources_517 = {{
    102,
}};
constexpr std::array<std::uint32_t, 1> port_resources_518 = {{
    103,
}};
constexpr std::array<std::uint32_t, 1> port_resources_519 = {{
    103,
}};
constexpr std::array<std::uint32_t, 1> port_resources_520 = {{
    240,
}};
constexpr std::array<std::uint32_t, 1> port_resources_521 = {{
    241,
}};
constexpr std::array<std::uint32_t, 1> port_resources_522 = {{
    242,
}};
constexpr std::array<std::uint32_t, 1> port_resources_523 = {{
    399,
}};
constexpr std::array<std::uint32_t, 1> port_resources_524 = {{
    399,
}};
constexpr std::array<std::uint32_t, 1> port_resources_525 = {{
    400,
}};
constexpr std::array<std::uint32_t, 1> port_resources_526 = {{
    400,
}};
constexpr std::array<std::uint32_t, 1> port_resources_527 = {{
    401,
}};
constexpr std::array<std::uint32_t, 1> port_resources_528 = {{
    401,
}};
constexpr std::array<std::uint32_t, 1> port_resources_529 = {{
    402,
}};
constexpr std::array<std::uint32_t, 1> port_resources_530 = {{
    402,
}};
constexpr std::array<std::uint32_t, 1> port_resources_531 = {{
    104,
}};
constexpr std::array<std::uint32_t, 1> port_resources_532 = {{
    104,
}};
constexpr std::array<std::uint32_t, 1> port_resources_533 = {{
    105,
}};
constexpr std::array<std::uint32_t, 1> port_resources_534 = {{
    105,
}};
constexpr std::array<std::uint32_t, 1> port_resources_535 = {{
    106,
}};
constexpr std::array<std::uint32_t, 1> port_resources_536 = {{
    106,
}};
constexpr std::array<std::uint32_t, 1> port_resources_537 = {{
    107,
}};
constexpr std::array<std::uint32_t, 1> port_resources_538 = {{
    107,
}};
constexpr std::array<std::uint32_t, 1> port_resources_539 = {{
    243,
}};
constexpr std::array<std::uint32_t, 1> port_resources_540 = {{
    244,
}};
constexpr std::array<std::uint32_t, 1> port_resources_541 = {{
    245,
}};
constexpr std::array<std::uint32_t, 1> port_resources_542 = {{
    403,
}};
constexpr std::array<std::uint32_t, 1> port_resources_543 = {{
    403,
}};
constexpr std::array<std::uint32_t, 1> port_resources_544 = {{
    404,
}};
constexpr std::array<std::uint32_t, 1> port_resources_545 = {{
    404,
}};
constexpr std::array<std::uint32_t, 1> port_resources_546 = {{
    405,
}};
constexpr std::array<std::uint32_t, 1> port_resources_547 = {{
    405,
}};
constexpr std::array<std::uint32_t, 1> port_resources_548 = {{
    406,
}};
constexpr std::array<std::uint32_t, 1> port_resources_549 = {{
    406,
}};
constexpr std::array<std::uint32_t, 1> port_resources_550 = {{
    108,
}};
constexpr std::array<std::uint32_t, 1> port_resources_551 = {{
    108,
}};
constexpr std::array<std::uint32_t, 1> port_resources_552 = {{
    109,
}};
constexpr std::array<std::uint32_t, 1> port_resources_553 = {{
    109,
}};
constexpr std::array<std::uint32_t, 1> port_resources_554 = {{
    110,
}};
constexpr std::array<std::uint32_t, 1> port_resources_555 = {{
    110,
}};
constexpr std::array<std::uint32_t, 1> port_resources_556 = {{
    111,
}};
constexpr std::array<std::uint32_t, 1> port_resources_557 = {{
    111,
}};
constexpr std::array<std::uint32_t, 1> port_resources_558 = {{
    246,
}};
constexpr std::array<std::uint32_t, 1> port_resources_559 = {{
    247,
}};
constexpr std::array<std::uint32_t, 1> port_resources_560 = {{
    248,
}};
constexpr std::array<std::uint32_t, 1> port_resources_561 = {{
    407,
}};
constexpr std::array<std::uint32_t, 1> port_resources_562 = {{
    407,
}};
constexpr std::array<std::uint32_t, 1> port_resources_563 = {{
    408,
}};
constexpr std::array<std::uint32_t, 1> port_resources_564 = {{
    408,
}};
constexpr std::array<std::uint32_t, 1> port_resources_565 = {{
    409,
}};
constexpr std::array<std::uint32_t, 1> port_resources_566 = {{
    409,
}};
constexpr std::array<std::uint32_t, 1> port_resources_567 = {{
    410,
}};
constexpr std::array<std::uint32_t, 1> port_resources_568 = {{
    410,
}};
constexpr std::array<std::uint32_t, 1> port_resources_569 = {{
    411,
}};
constexpr std::array<std::uint32_t, 1> port_resources_570 = {{
    411,
}};
constexpr std::array<std::uint32_t, 1> port_resources_571 = {{
    412,
}};
constexpr std::array<std::uint32_t, 1> port_resources_572 = {{
    412,
}};
constexpr std::array<std::uint32_t, 1> port_resources_573 = {{
    249,
}};
constexpr std::array<std::uint32_t, 1> port_resources_574 = {{
    112,
}};
constexpr std::array<std::uint32_t, 1> port_resources_575 = {{
    112,
}};
constexpr std::array<std::uint32_t, 1> port_resources_576 = {{
    113,
}};
constexpr std::array<std::uint32_t, 1> port_resources_577 = {{
    113,
}};
constexpr std::array<std::uint32_t, 1> port_resources_578 = {{
    114,
}};
constexpr std::array<std::uint32_t, 1> port_resources_579 = {{
    114,
}};
constexpr std::array<std::uint32_t, 1> port_resources_580 = {{
    115,
}};
constexpr std::array<std::uint32_t, 1> port_resources_581 = {{
    115,
}};
constexpr std::array<std::uint32_t, 1> port_resources_582 = {{
    250,
}};
constexpr std::array<std::uint32_t, 1> port_resources_583 = {{
    251,
}};
constexpr std::array<std::uint32_t, 1> port_resources_584 = {{
    252,
}};
constexpr std::array<std::uint32_t, 1> port_resources_585 = {{
    413,
}};
constexpr std::array<std::uint32_t, 1> port_resources_586 = {{
    413,
}};
constexpr std::array<std::uint32_t, 1> port_resources_587 = {{
    414,
}};
constexpr std::array<std::uint32_t, 1> port_resources_588 = {{
    414,
}};
constexpr std::array<std::uint32_t, 1> port_resources_589 = {{
    415,
}};
constexpr std::array<std::uint32_t, 1> port_resources_590 = {{
    415,
}};
constexpr std::array<std::uint32_t, 1> port_resources_591 = {{
    416,
}};
constexpr std::array<std::uint32_t, 1> port_resources_592 = {{
    416,
}};
constexpr std::array<std::uint32_t, 1> port_resources_593 = {{
    116,
}};
constexpr std::array<std::uint32_t, 1> port_resources_594 = {{
    116,
}};
constexpr std::array<std::uint32_t, 1> port_resources_595 = {{
    117,
}};
constexpr std::array<std::uint32_t, 1> port_resources_596 = {{
    117,
}};
constexpr std::array<std::uint32_t, 1> port_resources_597 = {{
    118,
}};
constexpr std::array<std::uint32_t, 1> port_resources_598 = {{
    118,
}};
constexpr std::array<std::uint32_t, 1> port_resources_599 = {{
    119,
}};
constexpr std::array<std::uint32_t, 1> port_resources_600 = {{
    119,
}};
constexpr std::array<std::uint32_t, 1> port_resources_601 = {{
    253,
}};
constexpr std::array<std::uint32_t, 1> port_resources_602 = {{
    254,
}};
constexpr std::array<std::uint32_t, 1> port_resources_603 = {{
    255,
}};
constexpr std::array<std::uint32_t, 1> port_resources_604 = {{
    417,
}};
constexpr std::array<std::uint32_t, 1> port_resources_605 = {{
    417,
}};
constexpr std::array<std::uint32_t, 1> port_resources_606 = {{
    418,
}};
constexpr std::array<std::uint32_t, 1> port_resources_607 = {{
    418,
}};
constexpr std::array<std::uint32_t, 1> port_resources_608 = {{
    419,
}};
constexpr std::array<std::uint32_t, 1> port_resources_609 = {{
    419,
}};
constexpr std::array<std::uint32_t, 1> port_resources_610 = {{
    420,
}};
constexpr std::array<std::uint32_t, 1> port_resources_611 = {{
    420,
}};
constexpr std::array<std::uint32_t, 1> port_resources_612 = {{
    120,
}};
constexpr std::array<std::uint32_t, 1> port_resources_613 = {{
    120,
}};
constexpr std::array<std::uint32_t, 1> port_resources_614 = {{
    121,
}};
constexpr std::array<std::uint32_t, 1> port_resources_615 = {{
    121,
}};
constexpr std::array<std::uint32_t, 1> port_resources_616 = {{
    122,
}};
constexpr std::array<std::uint32_t, 1> port_resources_617 = {{
    122,
}};
constexpr std::array<std::uint32_t, 1> port_resources_618 = {{
    123,
}};
constexpr std::array<std::uint32_t, 1> port_resources_619 = {{
    123,
}};
constexpr std::array<std::uint32_t, 1> port_resources_620 = {{
    256,
}};
constexpr std::array<std::uint32_t, 1> port_resources_621 = {{
    257,
}};
constexpr std::array<std::uint32_t, 1> port_resources_622 = {{
    258,
}};
constexpr std::array<std::uint32_t, 1> port_resources_623 = {{
    421,
}};
constexpr std::array<std::uint32_t, 1> port_resources_624 = {{
    421,
}};
constexpr std::array<std::uint32_t, 1> port_resources_625 = {{
    422,
}};
constexpr std::array<std::uint32_t, 1> port_resources_626 = {{
    422,
}};
constexpr std::array<std::uint32_t, 1> port_resources_627 = {{
    423,
}};
constexpr std::array<std::uint32_t, 1> port_resources_628 = {{
    423,
}};
constexpr std::array<std::uint32_t, 1> port_resources_629 = {{
    424,
}};
constexpr std::array<std::uint32_t, 1> port_resources_630 = {{
    424,
}};
constexpr std::array<std::uint32_t, 1> port_resources_631 = {{
    124,
}};
constexpr std::array<std::uint32_t, 1> port_resources_632 = {{
    124,
}};
constexpr std::array<std::uint32_t, 1> port_resources_633 = {{
    125,
}};
constexpr std::array<std::uint32_t, 1> port_resources_634 = {{
    125,
}};
constexpr std::array<std::uint32_t, 1> port_resources_635 = {{
    126,
}};
constexpr std::array<std::uint32_t, 1> port_resources_636 = {{
    126,
}};
constexpr std::array<std::uint32_t, 1> port_resources_637 = {{
    127,
}};
constexpr std::array<std::uint32_t, 1> port_resources_638 = {{
    127,
}};
constexpr std::array<std::uint32_t, 1> port_resources_639 = {{
    259,
}};
constexpr std::array<std::uint32_t, 1> port_resources_640 = {{
    260,
}};
constexpr std::array<std::uint32_t, 1> port_resources_641 = {{
    261,
}};
constexpr std::array<std::uint32_t, 1> port_resources_642 = {{
    425,
}};
constexpr std::array<std::uint32_t, 1> port_resources_643 = {{
    425,
}};
constexpr std::array<std::uint32_t, 1> port_resources_644 = {{
    426,
}};
constexpr std::array<std::uint32_t, 1> port_resources_645 = {{
    426,
}};
constexpr std::array<std::uint32_t, 1> port_resources_646 = {{
    427,
}};
constexpr std::array<std::uint32_t, 1> port_resources_647 = {{
    427,
}};
constexpr std::array<std::uint32_t, 1> port_resources_648 = {{
    428,
}};
constexpr std::array<std::uint32_t, 1> port_resources_649 = {{
    428,
}};
constexpr std::array<std::uint32_t, 1> port_resources_650 = {{
    429,
}};
constexpr std::array<std::uint32_t, 1> port_resources_651 = {{
    429,
}};
constexpr std::array<std::uint32_t, 1> port_resources_652 = {{
    430,
}};
constexpr std::array<std::uint32_t, 1> port_resources_653 = {{
    430,
}};
constexpr std::array<std::uint32_t, 1> port_resources_654 = {{
    262,
}};
constexpr std::array<std::uint32_t, 1> port_resources_655 = {{
    128,
}};
constexpr std::array<std::uint32_t, 1> port_resources_656 = {{
    128,
}};
constexpr std::array<std::uint32_t, 1> port_resources_657 = {{
    129,
}};
constexpr std::array<std::uint32_t, 1> port_resources_658 = {{
    129,
}};
constexpr std::array<std::uint32_t, 1> port_resources_659 = {{
    130,
}};
constexpr std::array<std::uint32_t, 1> port_resources_660 = {{
    130,
}};
constexpr std::array<std::uint32_t, 1> port_resources_661 = {{
    131,
}};
constexpr std::array<std::uint32_t, 1> port_resources_662 = {{
    131,
}};
constexpr std::array<std::uint32_t, 1> port_resources_663 = {{
    263,
}};
constexpr std::array<std::uint32_t, 1> port_resources_664 = {{
    264,
}};
constexpr std::array<std::uint32_t, 1> port_resources_665 = {{
    265,
}};
constexpr std::array<std::uint32_t, 1> port_resources_666 = {{
    431,
}};
constexpr std::array<std::uint32_t, 1> port_resources_667 = {{
    431,
}};
constexpr std::array<std::uint32_t, 1> port_resources_668 = {{
    432,
}};
constexpr std::array<std::uint32_t, 1> port_resources_669 = {{
    432,
}};
constexpr std::array<std::uint32_t, 1> port_resources_670 = {{
    433,
}};
constexpr std::array<std::uint32_t, 1> port_resources_671 = {{
    433,
}};
constexpr std::array<std::uint32_t, 1> port_resources_672 = {{
    434,
}};
constexpr std::array<std::uint32_t, 1> port_resources_673 = {{
    434,
}};
constexpr std::array<std::uint32_t, 1> port_resources_674 = {{
    132,
}};
constexpr std::array<std::uint32_t, 1> port_resources_675 = {{
    132,
}};
constexpr std::array<std::uint32_t, 1> port_resources_676 = {{
    133,
}};
constexpr std::array<std::uint32_t, 1> port_resources_677 = {{
    133,
}};
constexpr std::array<std::uint32_t, 1> port_resources_678 = {{
    134,
}};
constexpr std::array<std::uint32_t, 1> port_resources_679 = {{
    134,
}};
constexpr std::array<std::uint32_t, 1> port_resources_680 = {{
    135,
}};
constexpr std::array<std::uint32_t, 1> port_resources_681 = {{
    135,
}};
constexpr std::array<std::uint32_t, 1> port_resources_682 = {{
    266,
}};
constexpr std::array<std::uint32_t, 1> port_resources_683 = {{
    267,
}};
constexpr std::array<std::uint32_t, 1> port_resources_684 = {{
    268,
}};
constexpr std::array<std::uint32_t, 1> port_resources_685 = {{
    435,
}};
constexpr std::array<std::uint32_t, 1> port_resources_686 = {{
    435,
}};
constexpr std::array<std::uint32_t, 1> port_resources_687 = {{
    436,
}};
constexpr std::array<std::uint32_t, 1> port_resources_688 = {{
    436,
}};
constexpr std::array<std::uint32_t, 1> port_resources_689 = {{
    437,
}};
constexpr std::array<std::uint32_t, 1> port_resources_690 = {{
    437,
}};
constexpr std::array<std::uint32_t, 1> port_resources_691 = {{
    438,
}};
constexpr std::array<std::uint32_t, 1> port_resources_692 = {{
    438,
}};
constexpr std::array<std::uint32_t, 1> port_resources_693 = {{
    136,
}};
constexpr std::array<std::uint32_t, 1> port_resources_694 = {{
    136,
}};
constexpr std::array<std::uint32_t, 1> port_resources_695 = {{
    137,
}};
constexpr std::array<std::uint32_t, 1> port_resources_696 = {{
    137,
}};
constexpr std::array<std::uint32_t, 1> port_resources_697 = {{
    138,
}};
constexpr std::array<std::uint32_t, 1> port_resources_698 = {{
    138,
}};
constexpr std::array<std::uint32_t, 1> port_resources_699 = {{
    139,
}};
constexpr std::array<std::uint32_t, 1> port_resources_700 = {{
    139,
}};
constexpr std::array<std::uint32_t, 1> port_resources_701 = {{
    269,
}};
constexpr std::array<std::uint32_t, 1> port_resources_702 = {{
    270,
}};
constexpr std::array<std::uint32_t, 1> port_resources_703 = {{
    271,
}};
constexpr std::array<std::uint32_t, 1> port_resources_704 = {{
    439,
}};
constexpr std::array<std::uint32_t, 1> port_resources_705 = {{
    439,
}};
constexpr std::array<std::uint32_t, 1> port_resources_706 = {{
    440,
}};
constexpr std::array<std::uint32_t, 1> port_resources_707 = {{
    440,
}};
constexpr std::array<std::uint32_t, 1> port_resources_708 = {{
    441,
}};
constexpr std::array<std::uint32_t, 1> port_resources_709 = {{
    441,
}};
constexpr std::array<std::uint32_t, 1> port_resources_710 = {{
    442,
}};
constexpr std::array<std::uint32_t, 1> port_resources_711 = {{
    442,
}};
constexpr std::array<std::uint32_t, 1> port_resources_712 = {{
    140,
}};
constexpr std::array<std::uint32_t, 1> port_resources_713 = {{
    140,
}};
constexpr std::array<std::uint32_t, 1> port_resources_714 = {{
    141,
}};
constexpr std::array<std::uint32_t, 1> port_resources_715 = {{
    141,
}};
constexpr std::array<std::uint32_t, 1> port_resources_716 = {{
    142,
}};
constexpr std::array<std::uint32_t, 1> port_resources_717 = {{
    142,
}};
constexpr std::array<std::uint32_t, 1> port_resources_718 = {{
    143,
}};
constexpr std::array<std::uint32_t, 1> port_resources_719 = {{
    143,
}};
constexpr std::array<std::uint32_t, 1> port_resources_720 = {{
    272,
}};
constexpr std::array<std::uint32_t, 1> port_resources_721 = {{
    273,
}};
constexpr std::array<std::uint32_t, 1> port_resources_722 = {{
    274,
}};
constexpr std::array<std::uint32_t, 1> port_resources_723 = {{
    443,
}};
constexpr std::array<std::uint32_t, 1> port_resources_724 = {{
    443,
}};
constexpr std::array<std::uint32_t, 1> port_resources_725 = {{
    444,
}};
constexpr std::array<std::uint32_t, 1> port_resources_726 = {{
    444,
}};
constexpr std::array<std::uint32_t, 1> port_resources_727 = {{
    445,
}};
constexpr std::array<std::uint32_t, 1> port_resources_728 = {{
    445,
}};
constexpr std::array<std::uint32_t, 1> port_resources_729 = {{
    446,
}};
constexpr std::array<std::uint32_t, 1> port_resources_730 = {{
    446,
}};
constexpr std::array<std::uint32_t, 1> port_resources_731 = {{
    447,
}};
constexpr std::array<std::uint32_t, 1> port_resources_732 = {{
    447,
}};
constexpr std::array<std::uint32_t, 1> port_resources_733 = {{
    448,
}};
constexpr std::array<std::uint32_t, 1> port_resources_734 = {{
    448,
}};
constexpr std::array<std::uint32_t, 1> port_resources_735 = {{
    275,
}};
constexpr std::array<std::uint32_t, 1> port_resources_736 = {{
    144,
}};
constexpr std::array<std::uint32_t, 1> port_resources_737 = {{
    144,
}};
constexpr std::array<std::uint32_t, 1> port_resources_738 = {{
    145,
}};
constexpr std::array<std::uint32_t, 1> port_resources_739 = {{
    145,
}};
constexpr std::array<std::uint32_t, 1> port_resources_740 = {{
    146,
}};
constexpr std::array<std::uint32_t, 1> port_resources_741 = {{
    146,
}};
constexpr std::array<std::uint32_t, 1> port_resources_742 = {{
    147,
}};
constexpr std::array<std::uint32_t, 1> port_resources_743 = {{
    147,
}};
constexpr std::array<std::uint32_t, 1> port_resources_744 = {{
    276,
}};
constexpr std::array<std::uint32_t, 1> port_resources_745 = {{
    277,
}};
constexpr std::array<std::uint32_t, 1> port_resources_746 = {{
    278,
}};
constexpr std::array<std::uint32_t, 1> port_resources_747 = {{
    449,
}};
constexpr std::array<std::uint32_t, 1> port_resources_748 = {{
    449,
}};
constexpr std::array<std::uint32_t, 1> port_resources_749 = {{
    450,
}};
constexpr std::array<std::uint32_t, 1> port_resources_750 = {{
    450,
}};
constexpr std::array<std::uint32_t, 1> port_resources_751 = {{
    451,
}};
constexpr std::array<std::uint32_t, 1> port_resources_752 = {{
    451,
}};
constexpr std::array<std::uint32_t, 1> port_resources_753 = {{
    452,
}};
constexpr std::array<std::uint32_t, 1> port_resources_754 = {{
    452,
}};
constexpr std::array<std::uint32_t, 1> port_resources_755 = {{
    148,
}};
constexpr std::array<std::uint32_t, 1> port_resources_756 = {{
    148,
}};
constexpr std::array<std::uint32_t, 1> port_resources_757 = {{
    149,
}};
constexpr std::array<std::uint32_t, 1> port_resources_758 = {{
    149,
}};
constexpr std::array<std::uint32_t, 1> port_resources_759 = {{
    150,
}};
constexpr std::array<std::uint32_t, 1> port_resources_760 = {{
    150,
}};
constexpr std::array<std::uint32_t, 1> port_resources_761 = {{
    151,
}};
constexpr std::array<std::uint32_t, 1> port_resources_762 = {{
    151,
}};
constexpr std::array<std::uint32_t, 1> port_resources_763 = {{
    279,
}};
constexpr std::array<std::uint32_t, 1> port_resources_764 = {{
    280,
}};
constexpr std::array<std::uint32_t, 1> port_resources_765 = {{
    281,
}};
constexpr std::array<std::uint32_t, 1> port_resources_766 = {{
    453,
}};
constexpr std::array<std::uint32_t, 1> port_resources_767 = {{
    453,
}};
constexpr std::array<std::uint32_t, 1> port_resources_768 = {{
    454,
}};
constexpr std::array<std::uint32_t, 1> port_resources_769 = {{
    454,
}};
constexpr std::array<std::uint32_t, 1> port_resources_770 = {{
    455,
}};
constexpr std::array<std::uint32_t, 1> port_resources_771 = {{
    455,
}};
constexpr std::array<std::uint32_t, 1> port_resources_772 = {{
    456,
}};
constexpr std::array<std::uint32_t, 1> port_resources_773 = {{
    456,
}};
constexpr std::array<std::uint32_t, 1> port_resources_774 = {{
    152,
}};
constexpr std::array<std::uint32_t, 1> port_resources_775 = {{
    152,
}};
constexpr std::array<std::uint32_t, 1> port_resources_776 = {{
    153,
}};
constexpr std::array<std::uint32_t, 1> port_resources_777 = {{
    153,
}};
constexpr std::array<std::uint32_t, 1> port_resources_778 = {{
    154,
}};
constexpr std::array<std::uint32_t, 1> port_resources_779 = {{
    154,
}};
constexpr std::array<std::uint32_t, 1> port_resources_780 = {{
    155,
}};
constexpr std::array<std::uint32_t, 1> port_resources_781 = {{
    155,
}};
constexpr std::array<std::uint32_t, 1> port_resources_782 = {{
    282,
}};
constexpr std::array<std::uint32_t, 1> port_resources_783 = {{
    283,
}};
constexpr std::array<std::uint32_t, 1> port_resources_784 = {{
    284,
}};
constexpr std::array<std::uint32_t, 1> port_resources_785 = {{
    457,
}};
constexpr std::array<std::uint32_t, 1> port_resources_786 = {{
    457,
}};
constexpr std::array<std::uint32_t, 1> port_resources_787 = {{
    458,
}};
constexpr std::array<std::uint32_t, 1> port_resources_788 = {{
    458,
}};
constexpr std::array<std::uint32_t, 1> port_resources_789 = {{
    459,
}};
constexpr std::array<std::uint32_t, 1> port_resources_790 = {{
    459,
}};
constexpr std::array<std::uint32_t, 1> port_resources_791 = {{
    460,
}};
constexpr std::array<std::uint32_t, 1> port_resources_792 = {{
    460,
}};
constexpr std::array<std::uint32_t, 1> port_resources_793 = {{
    461,
}};
constexpr std::array<std::uint32_t, 1> port_resources_794 = {{
    461,
}};
constexpr std::array<std::uint32_t, 1> port_resources_795 = {{
    462,
}};
constexpr std::array<std::uint32_t, 1> port_resources_796 = {{
    462,
}};
constexpr std::array<Port, 797> ports = {{
    {std::string_view("hbm:data", 8), 0, PortKind::Storage, 3, 0, view(port_resources_0)},
    {std::string_view("llc:data", 8), 1, PortKind::Storage, 3, 1, view(port_resources_1)},
    {std::string_view("hbm_to_llc:src", 14), 2, PortKind::Link, 1, none, view(port_resources_2)},
    {std::string_view("hbm_to_llc:dst", 14), 2, PortKind::Link, 2, none, view(port_resources_3)},
    {std::string_view("llc_to_hbm:src", 14), 3, PortKind::Link, 1, none, view(port_resources_4)},
    {std::string_view("llc_to_hbm:dst", 14), 3, PortKind::Link, 2, none, view(port_resources_5)},
    {std::string_view("ce0.l2:data", 11), 4, PortKind::Storage, 3, 2, view(port_resources_6)},
    {std::string_view("ce0.cu0.cube:inputs", 19), 5, PortKind::Compute, 1, none, view(port_resources_7)},
    {std::string_view("ce0.cu0.cube:outputs", 20), 5, PortKind::Compute, 2, none, view(port_resources_8)},
    {std::string_view("ce0.cu0.simd:inputs", 19), 6, PortKind::Compute, 1, none, view(port_resources_9)},
    {std::string_view("ce0.cu0.simd:outputs", 20), 6, PortKind::Compute, 2, none, view(port_resources_10)},
    {std::string_view("ce0.cu0.sfu:inputs", 18), 7, PortKind::Compute, 1, none, view(port_resources_11)},
    {std::string_view("ce0.cu0.sfu:outputs", 19), 7, PortKind::Compute, 2, none, view(port_resources_12)},
    {std::string_view("ce0.cu0.shfl:inputs", 19), 8, PortKind::Compute, 1, none, view(port_resources_13)},
    {std::string_view("ce0.cu0.shfl:outputs", 20), 8, PortKind::Compute, 2, none, view(port_resources_14)},
    {std::string_view("ce0.cu0.tsm:data", 16), 9, PortKind::Storage, 3, 3, view(port_resources_15)},
    {std::string_view("ce0.cu0.kvd:data", 16), 10, PortKind::Storage, 3, 4, view(port_resources_16)},
    {std::string_view("ce0.cu0.register:data", 21), 11, PortKind::Storage, 3, 5, view(port_resources_17)},
    {std::string_view("ce0.to_cu0_tsm:src", 18), 12, PortKind::Link, 1, none, view(port_resources_18)},
    {std::string_view("ce0.to_cu0_tsm:dst", 18), 12, PortKind::Link, 2, none, view(port_resources_19)},
    {std::string_view("ce0.from_cu0_tsm:src", 20), 13, PortKind::Link, 1, none, view(port_resources_20)},
    {std::string_view("ce0.from_cu0_tsm:dst", 20), 13, PortKind::Link, 2, none, view(port_resources_21)},
    {std::string_view("ce0.to_cu0_kvd:src", 18), 14, PortKind::Link, 1, none, view(port_resources_22)},
    {std::string_view("ce0.to_cu0_kvd:dst", 18), 14, PortKind::Link, 2, none, view(port_resources_23)},
    {std::string_view("ce0.from_cu0_kvd:src", 20), 15, PortKind::Link, 1, none, view(port_resources_24)},
    {std::string_view("ce0.from_cu0_kvd:dst", 20), 15, PortKind::Link, 2, none, view(port_resources_25)},
    {std::string_view("ce0.cu1.cube:inputs", 19), 16, PortKind::Compute, 1, none, view(port_resources_26)},
    {std::string_view("ce0.cu1.cube:outputs", 20), 16, PortKind::Compute, 2, none, view(port_resources_27)},
    {std::string_view("ce0.cu1.simd:inputs", 19), 17, PortKind::Compute, 1, none, view(port_resources_28)},
    {std::string_view("ce0.cu1.simd:outputs", 20), 17, PortKind::Compute, 2, none, view(port_resources_29)},
    {std::string_view("ce0.cu1.sfu:inputs", 18), 18, PortKind::Compute, 1, none, view(port_resources_30)},
    {std::string_view("ce0.cu1.sfu:outputs", 19), 18, PortKind::Compute, 2, none, view(port_resources_31)},
    {std::string_view("ce0.cu1.shfl:inputs", 19), 19, PortKind::Compute, 1, none, view(port_resources_32)},
    {std::string_view("ce0.cu1.shfl:outputs", 20), 19, PortKind::Compute, 2, none, view(port_resources_33)},
    {std::string_view("ce0.cu1.tsm:data", 16), 20, PortKind::Storage, 3, 6, view(port_resources_34)},
    {std::string_view("ce0.cu1.kvd:data", 16), 21, PortKind::Storage, 3, 7, view(port_resources_35)},
    {std::string_view("ce0.cu1.register:data", 21), 22, PortKind::Storage, 3, 8, view(port_resources_36)},
    {std::string_view("ce0.to_cu1_tsm:src", 18), 23, PortKind::Link, 1, none, view(port_resources_37)},
    {std::string_view("ce0.to_cu1_tsm:dst", 18), 23, PortKind::Link, 2, none, view(port_resources_38)},
    {std::string_view("ce0.from_cu1_tsm:src", 20), 24, PortKind::Link, 1, none, view(port_resources_39)},
    {std::string_view("ce0.from_cu1_tsm:dst", 20), 24, PortKind::Link, 2, none, view(port_resources_40)},
    {std::string_view("ce0.to_cu1_kvd:src", 18), 25, PortKind::Link, 1, none, view(port_resources_41)},
    {std::string_view("ce0.to_cu1_kvd:dst", 18), 25, PortKind::Link, 2, none, view(port_resources_42)},
    {std::string_view("ce0.from_cu1_kvd:src", 20), 26, PortKind::Link, 1, none, view(port_resources_43)},
    {std::string_view("ce0.from_cu1_kvd:dst", 20), 26, PortKind::Link, 2, none, view(port_resources_44)},
    {std::string_view("ce0.cu2.cube:inputs", 19), 27, PortKind::Compute, 1, none, view(port_resources_45)},
    {std::string_view("ce0.cu2.cube:outputs", 20), 27, PortKind::Compute, 2, none, view(port_resources_46)},
    {std::string_view("ce0.cu2.simd:inputs", 19), 28, PortKind::Compute, 1, none, view(port_resources_47)},
    {std::string_view("ce0.cu2.simd:outputs", 20), 28, PortKind::Compute, 2, none, view(port_resources_48)},
    {std::string_view("ce0.cu2.sfu:inputs", 18), 29, PortKind::Compute, 1, none, view(port_resources_49)},
    {std::string_view("ce0.cu2.sfu:outputs", 19), 29, PortKind::Compute, 2, none, view(port_resources_50)},
    {std::string_view("ce0.cu2.shfl:inputs", 19), 30, PortKind::Compute, 1, none, view(port_resources_51)},
    {std::string_view("ce0.cu2.shfl:outputs", 20), 30, PortKind::Compute, 2, none, view(port_resources_52)},
    {std::string_view("ce0.cu2.tsm:data", 16), 31, PortKind::Storage, 3, 9, view(port_resources_53)},
    {std::string_view("ce0.cu2.kvd:data", 16), 32, PortKind::Storage, 3, 10, view(port_resources_54)},
    {std::string_view("ce0.cu2.register:data", 21), 33, PortKind::Storage, 3, 11, view(port_resources_55)},
    {std::string_view("ce0.to_cu2_tsm:src", 18), 34, PortKind::Link, 1, none, view(port_resources_56)},
    {std::string_view("ce0.to_cu2_tsm:dst", 18), 34, PortKind::Link, 2, none, view(port_resources_57)},
    {std::string_view("ce0.from_cu2_tsm:src", 20), 35, PortKind::Link, 1, none, view(port_resources_58)},
    {std::string_view("ce0.from_cu2_tsm:dst", 20), 35, PortKind::Link, 2, none, view(port_resources_59)},
    {std::string_view("ce0.to_cu2_kvd:src", 18), 36, PortKind::Link, 1, none, view(port_resources_60)},
    {std::string_view("ce0.to_cu2_kvd:dst", 18), 36, PortKind::Link, 2, none, view(port_resources_61)},
    {std::string_view("ce0.from_cu2_kvd:src", 20), 37, PortKind::Link, 1, none, view(port_resources_62)},
    {std::string_view("ce0.from_cu2_kvd:dst", 20), 37, PortKind::Link, 2, none, view(port_resources_63)},
    {std::string_view("ce0.cu3.cube:inputs", 19), 38, PortKind::Compute, 1, none, view(port_resources_64)},
    {std::string_view("ce0.cu3.cube:outputs", 20), 38, PortKind::Compute, 2, none, view(port_resources_65)},
    {std::string_view("ce0.cu3.simd:inputs", 19), 39, PortKind::Compute, 1, none, view(port_resources_66)},
    {std::string_view("ce0.cu3.simd:outputs", 20), 39, PortKind::Compute, 2, none, view(port_resources_67)},
    {std::string_view("ce0.cu3.sfu:inputs", 18), 40, PortKind::Compute, 1, none, view(port_resources_68)},
    {std::string_view("ce0.cu3.sfu:outputs", 19), 40, PortKind::Compute, 2, none, view(port_resources_69)},
    {std::string_view("ce0.cu3.shfl:inputs", 19), 41, PortKind::Compute, 1, none, view(port_resources_70)},
    {std::string_view("ce0.cu3.shfl:outputs", 20), 41, PortKind::Compute, 2, none, view(port_resources_71)},
    {std::string_view("ce0.cu3.tsm:data", 16), 42, PortKind::Storage, 3, 12, view(port_resources_72)},
    {std::string_view("ce0.cu3.kvd:data", 16), 43, PortKind::Storage, 3, 13, view(port_resources_73)},
    {std::string_view("ce0.cu3.register:data", 21), 44, PortKind::Storage, 3, 14, view(port_resources_74)},
    {std::string_view("ce0.to_cu3_tsm:src", 18), 45, PortKind::Link, 1, none, view(port_resources_75)},
    {std::string_view("ce0.to_cu3_tsm:dst", 18), 45, PortKind::Link, 2, none, view(port_resources_76)},
    {std::string_view("ce0.from_cu3_tsm:src", 20), 46, PortKind::Link, 1, none, view(port_resources_77)},
    {std::string_view("ce0.from_cu3_tsm:dst", 20), 46, PortKind::Link, 2, none, view(port_resources_78)},
    {std::string_view("ce0.to_cu3_kvd:src", 18), 47, PortKind::Link, 1, none, view(port_resources_79)},
    {std::string_view("ce0.to_cu3_kvd:dst", 18), 47, PortKind::Link, 2, none, view(port_resources_80)},
    {std::string_view("ce0.from_cu3_kvd:src", 20), 48, PortKind::Link, 1, none, view(port_resources_81)},
    {std::string_view("ce0.from_cu3_kvd:dst", 20), 48, PortKind::Link, 2, none, view(port_resources_82)},
    {std::string_view("to_ce0:src", 10), 49, PortKind::Link, 1, none, view(port_resources_83)},
    {std::string_view("to_ce0:dst", 10), 49, PortKind::Link, 2, none, view(port_resources_84)},
    {std::string_view("from_ce0:src", 12), 50, PortKind::Link, 1, none, view(port_resources_85)},
    {std::string_view("from_ce0:dst", 12), 50, PortKind::Link, 2, none, view(port_resources_86)},
    {std::string_view("ce1.l2:data", 11), 51, PortKind::Storage, 3, 15, view(port_resources_87)},
    {std::string_view("ce1.cu0.cube:inputs", 19), 52, PortKind::Compute, 1, none, view(port_resources_88)},
    {std::string_view("ce1.cu0.cube:outputs", 20), 52, PortKind::Compute, 2, none, view(port_resources_89)},
    {std::string_view("ce1.cu0.simd:inputs", 19), 53, PortKind::Compute, 1, none, view(port_resources_90)},
    {std::string_view("ce1.cu0.simd:outputs", 20), 53, PortKind::Compute, 2, none, view(port_resources_91)},
    {std::string_view("ce1.cu0.sfu:inputs", 18), 54, PortKind::Compute, 1, none, view(port_resources_92)},
    {std::string_view("ce1.cu0.sfu:outputs", 19), 54, PortKind::Compute, 2, none, view(port_resources_93)},
    {std::string_view("ce1.cu0.shfl:inputs", 19), 55, PortKind::Compute, 1, none, view(port_resources_94)},
    {std::string_view("ce1.cu0.shfl:outputs", 20), 55, PortKind::Compute, 2, none, view(port_resources_95)},
    {std::string_view("ce1.cu0.tsm:data", 16), 56, PortKind::Storage, 3, 16, view(port_resources_96)},
    {std::string_view("ce1.cu0.kvd:data", 16), 57, PortKind::Storage, 3, 17, view(port_resources_97)},
    {std::string_view("ce1.cu0.register:data", 21), 58, PortKind::Storage, 3, 18, view(port_resources_98)},
    {std::string_view("ce1.to_cu0_tsm:src", 18), 59, PortKind::Link, 1, none, view(port_resources_99)},
    {std::string_view("ce1.to_cu0_tsm:dst", 18), 59, PortKind::Link, 2, none, view(port_resources_100)},
    {std::string_view("ce1.from_cu0_tsm:src", 20), 60, PortKind::Link, 1, none, view(port_resources_101)},
    {std::string_view("ce1.from_cu0_tsm:dst", 20), 60, PortKind::Link, 2, none, view(port_resources_102)},
    {std::string_view("ce1.to_cu0_kvd:src", 18), 61, PortKind::Link, 1, none, view(port_resources_103)},
    {std::string_view("ce1.to_cu0_kvd:dst", 18), 61, PortKind::Link, 2, none, view(port_resources_104)},
    {std::string_view("ce1.from_cu0_kvd:src", 20), 62, PortKind::Link, 1, none, view(port_resources_105)},
    {std::string_view("ce1.from_cu0_kvd:dst", 20), 62, PortKind::Link, 2, none, view(port_resources_106)},
    {std::string_view("ce1.cu1.cube:inputs", 19), 63, PortKind::Compute, 1, none, view(port_resources_107)},
    {std::string_view("ce1.cu1.cube:outputs", 20), 63, PortKind::Compute, 2, none, view(port_resources_108)},
    {std::string_view("ce1.cu1.simd:inputs", 19), 64, PortKind::Compute, 1, none, view(port_resources_109)},
    {std::string_view("ce1.cu1.simd:outputs", 20), 64, PortKind::Compute, 2, none, view(port_resources_110)},
    {std::string_view("ce1.cu1.sfu:inputs", 18), 65, PortKind::Compute, 1, none, view(port_resources_111)},
    {std::string_view("ce1.cu1.sfu:outputs", 19), 65, PortKind::Compute, 2, none, view(port_resources_112)},
    {std::string_view("ce1.cu1.shfl:inputs", 19), 66, PortKind::Compute, 1, none, view(port_resources_113)},
    {std::string_view("ce1.cu1.shfl:outputs", 20), 66, PortKind::Compute, 2, none, view(port_resources_114)},
    {std::string_view("ce1.cu1.tsm:data", 16), 67, PortKind::Storage, 3, 19, view(port_resources_115)},
    {std::string_view("ce1.cu1.kvd:data", 16), 68, PortKind::Storage, 3, 20, view(port_resources_116)},
    {std::string_view("ce1.cu1.register:data", 21), 69, PortKind::Storage, 3, 21, view(port_resources_117)},
    {std::string_view("ce1.to_cu1_tsm:src", 18), 70, PortKind::Link, 1, none, view(port_resources_118)},
    {std::string_view("ce1.to_cu1_tsm:dst", 18), 70, PortKind::Link, 2, none, view(port_resources_119)},
    {std::string_view("ce1.from_cu1_tsm:src", 20), 71, PortKind::Link, 1, none, view(port_resources_120)},
    {std::string_view("ce1.from_cu1_tsm:dst", 20), 71, PortKind::Link, 2, none, view(port_resources_121)},
    {std::string_view("ce1.to_cu1_kvd:src", 18), 72, PortKind::Link, 1, none, view(port_resources_122)},
    {std::string_view("ce1.to_cu1_kvd:dst", 18), 72, PortKind::Link, 2, none, view(port_resources_123)},
    {std::string_view("ce1.from_cu1_kvd:src", 20), 73, PortKind::Link, 1, none, view(port_resources_124)},
    {std::string_view("ce1.from_cu1_kvd:dst", 20), 73, PortKind::Link, 2, none, view(port_resources_125)},
    {std::string_view("ce1.cu2.cube:inputs", 19), 74, PortKind::Compute, 1, none, view(port_resources_126)},
    {std::string_view("ce1.cu2.cube:outputs", 20), 74, PortKind::Compute, 2, none, view(port_resources_127)},
    {std::string_view("ce1.cu2.simd:inputs", 19), 75, PortKind::Compute, 1, none, view(port_resources_128)},
    {std::string_view("ce1.cu2.simd:outputs", 20), 75, PortKind::Compute, 2, none, view(port_resources_129)},
    {std::string_view("ce1.cu2.sfu:inputs", 18), 76, PortKind::Compute, 1, none, view(port_resources_130)},
    {std::string_view("ce1.cu2.sfu:outputs", 19), 76, PortKind::Compute, 2, none, view(port_resources_131)},
    {std::string_view("ce1.cu2.shfl:inputs", 19), 77, PortKind::Compute, 1, none, view(port_resources_132)},
    {std::string_view("ce1.cu2.shfl:outputs", 20), 77, PortKind::Compute, 2, none, view(port_resources_133)},
    {std::string_view("ce1.cu2.tsm:data", 16), 78, PortKind::Storage, 3, 22, view(port_resources_134)},
    {std::string_view("ce1.cu2.kvd:data", 16), 79, PortKind::Storage, 3, 23, view(port_resources_135)},
    {std::string_view("ce1.cu2.register:data", 21), 80, PortKind::Storage, 3, 24, view(port_resources_136)},
    {std::string_view("ce1.to_cu2_tsm:src", 18), 81, PortKind::Link, 1, none, view(port_resources_137)},
    {std::string_view("ce1.to_cu2_tsm:dst", 18), 81, PortKind::Link, 2, none, view(port_resources_138)},
    {std::string_view("ce1.from_cu2_tsm:src", 20), 82, PortKind::Link, 1, none, view(port_resources_139)},
    {std::string_view("ce1.from_cu2_tsm:dst", 20), 82, PortKind::Link, 2, none, view(port_resources_140)},
    {std::string_view("ce1.to_cu2_kvd:src", 18), 83, PortKind::Link, 1, none, view(port_resources_141)},
    {std::string_view("ce1.to_cu2_kvd:dst", 18), 83, PortKind::Link, 2, none, view(port_resources_142)},
    {std::string_view("ce1.from_cu2_kvd:src", 20), 84, PortKind::Link, 1, none, view(port_resources_143)},
    {std::string_view("ce1.from_cu2_kvd:dst", 20), 84, PortKind::Link, 2, none, view(port_resources_144)},
    {std::string_view("ce1.cu3.cube:inputs", 19), 85, PortKind::Compute, 1, none, view(port_resources_145)},
    {std::string_view("ce1.cu3.cube:outputs", 20), 85, PortKind::Compute, 2, none, view(port_resources_146)},
    {std::string_view("ce1.cu3.simd:inputs", 19), 86, PortKind::Compute, 1, none, view(port_resources_147)},
    {std::string_view("ce1.cu3.simd:outputs", 20), 86, PortKind::Compute, 2, none, view(port_resources_148)},
    {std::string_view("ce1.cu3.sfu:inputs", 18), 87, PortKind::Compute, 1, none, view(port_resources_149)},
    {std::string_view("ce1.cu3.sfu:outputs", 19), 87, PortKind::Compute, 2, none, view(port_resources_150)},
    {std::string_view("ce1.cu3.shfl:inputs", 19), 88, PortKind::Compute, 1, none, view(port_resources_151)},
    {std::string_view("ce1.cu3.shfl:outputs", 20), 88, PortKind::Compute, 2, none, view(port_resources_152)},
    {std::string_view("ce1.cu3.tsm:data", 16), 89, PortKind::Storage, 3, 25, view(port_resources_153)},
    {std::string_view("ce1.cu3.kvd:data", 16), 90, PortKind::Storage, 3, 26, view(port_resources_154)},
    {std::string_view("ce1.cu3.register:data", 21), 91, PortKind::Storage, 3, 27, view(port_resources_155)},
    {std::string_view("ce1.to_cu3_tsm:src", 18), 92, PortKind::Link, 1, none, view(port_resources_156)},
    {std::string_view("ce1.to_cu3_tsm:dst", 18), 92, PortKind::Link, 2, none, view(port_resources_157)},
    {std::string_view("ce1.from_cu3_tsm:src", 20), 93, PortKind::Link, 1, none, view(port_resources_158)},
    {std::string_view("ce1.from_cu3_tsm:dst", 20), 93, PortKind::Link, 2, none, view(port_resources_159)},
    {std::string_view("ce1.to_cu3_kvd:src", 18), 94, PortKind::Link, 1, none, view(port_resources_160)},
    {std::string_view("ce1.to_cu3_kvd:dst", 18), 94, PortKind::Link, 2, none, view(port_resources_161)},
    {std::string_view("ce1.from_cu3_kvd:src", 20), 95, PortKind::Link, 1, none, view(port_resources_162)},
    {std::string_view("ce1.from_cu3_kvd:dst", 20), 95, PortKind::Link, 2, none, view(port_resources_163)},
    {std::string_view("to_ce1:src", 10), 96, PortKind::Link, 1, none, view(port_resources_164)},
    {std::string_view("to_ce1:dst", 10), 96, PortKind::Link, 2, none, view(port_resources_165)},
    {std::string_view("from_ce1:src", 12), 97, PortKind::Link, 1, none, view(port_resources_166)},
    {std::string_view("from_ce1:dst", 12), 97, PortKind::Link, 2, none, view(port_resources_167)},
    {std::string_view("ce2.l2:data", 11), 98, PortKind::Storage, 3, 28, view(port_resources_168)},
    {std::string_view("ce2.cu0.cube:inputs", 19), 99, PortKind::Compute, 1, none, view(port_resources_169)},
    {std::string_view("ce2.cu0.cube:outputs", 20), 99, PortKind::Compute, 2, none, view(port_resources_170)},
    {std::string_view("ce2.cu0.simd:inputs", 19), 100, PortKind::Compute, 1, none, view(port_resources_171)},
    {std::string_view("ce2.cu0.simd:outputs", 20), 100, PortKind::Compute, 2, none, view(port_resources_172)},
    {std::string_view("ce2.cu0.sfu:inputs", 18), 101, PortKind::Compute, 1, none, view(port_resources_173)},
    {std::string_view("ce2.cu0.sfu:outputs", 19), 101, PortKind::Compute, 2, none, view(port_resources_174)},
    {std::string_view("ce2.cu0.shfl:inputs", 19), 102, PortKind::Compute, 1, none, view(port_resources_175)},
    {std::string_view("ce2.cu0.shfl:outputs", 20), 102, PortKind::Compute, 2, none, view(port_resources_176)},
    {std::string_view("ce2.cu0.tsm:data", 16), 103, PortKind::Storage, 3, 29, view(port_resources_177)},
    {std::string_view("ce2.cu0.kvd:data", 16), 104, PortKind::Storage, 3, 30, view(port_resources_178)},
    {std::string_view("ce2.cu0.register:data", 21), 105, PortKind::Storage, 3, 31, view(port_resources_179)},
    {std::string_view("ce2.to_cu0_tsm:src", 18), 106, PortKind::Link, 1, none, view(port_resources_180)},
    {std::string_view("ce2.to_cu0_tsm:dst", 18), 106, PortKind::Link, 2, none, view(port_resources_181)},
    {std::string_view("ce2.from_cu0_tsm:src", 20), 107, PortKind::Link, 1, none, view(port_resources_182)},
    {std::string_view("ce2.from_cu0_tsm:dst", 20), 107, PortKind::Link, 2, none, view(port_resources_183)},
    {std::string_view("ce2.to_cu0_kvd:src", 18), 108, PortKind::Link, 1, none, view(port_resources_184)},
    {std::string_view("ce2.to_cu0_kvd:dst", 18), 108, PortKind::Link, 2, none, view(port_resources_185)},
    {std::string_view("ce2.from_cu0_kvd:src", 20), 109, PortKind::Link, 1, none, view(port_resources_186)},
    {std::string_view("ce2.from_cu0_kvd:dst", 20), 109, PortKind::Link, 2, none, view(port_resources_187)},
    {std::string_view("ce2.cu1.cube:inputs", 19), 110, PortKind::Compute, 1, none, view(port_resources_188)},
    {std::string_view("ce2.cu1.cube:outputs", 20), 110, PortKind::Compute, 2, none, view(port_resources_189)},
    {std::string_view("ce2.cu1.simd:inputs", 19), 111, PortKind::Compute, 1, none, view(port_resources_190)},
    {std::string_view("ce2.cu1.simd:outputs", 20), 111, PortKind::Compute, 2, none, view(port_resources_191)},
    {std::string_view("ce2.cu1.sfu:inputs", 18), 112, PortKind::Compute, 1, none, view(port_resources_192)},
    {std::string_view("ce2.cu1.sfu:outputs", 19), 112, PortKind::Compute, 2, none, view(port_resources_193)},
    {std::string_view("ce2.cu1.shfl:inputs", 19), 113, PortKind::Compute, 1, none, view(port_resources_194)},
    {std::string_view("ce2.cu1.shfl:outputs", 20), 113, PortKind::Compute, 2, none, view(port_resources_195)},
    {std::string_view("ce2.cu1.tsm:data", 16), 114, PortKind::Storage, 3, 32, view(port_resources_196)},
    {std::string_view("ce2.cu1.kvd:data", 16), 115, PortKind::Storage, 3, 33, view(port_resources_197)},
    {std::string_view("ce2.cu1.register:data", 21), 116, PortKind::Storage, 3, 34, view(port_resources_198)},
    {std::string_view("ce2.to_cu1_tsm:src", 18), 117, PortKind::Link, 1, none, view(port_resources_199)},
    {std::string_view("ce2.to_cu1_tsm:dst", 18), 117, PortKind::Link, 2, none, view(port_resources_200)},
    {std::string_view("ce2.from_cu1_tsm:src", 20), 118, PortKind::Link, 1, none, view(port_resources_201)},
    {std::string_view("ce2.from_cu1_tsm:dst", 20), 118, PortKind::Link, 2, none, view(port_resources_202)},
    {std::string_view("ce2.to_cu1_kvd:src", 18), 119, PortKind::Link, 1, none, view(port_resources_203)},
    {std::string_view("ce2.to_cu1_kvd:dst", 18), 119, PortKind::Link, 2, none, view(port_resources_204)},
    {std::string_view("ce2.from_cu1_kvd:src", 20), 120, PortKind::Link, 1, none, view(port_resources_205)},
    {std::string_view("ce2.from_cu1_kvd:dst", 20), 120, PortKind::Link, 2, none, view(port_resources_206)},
    {std::string_view("ce2.cu2.cube:inputs", 19), 121, PortKind::Compute, 1, none, view(port_resources_207)},
    {std::string_view("ce2.cu2.cube:outputs", 20), 121, PortKind::Compute, 2, none, view(port_resources_208)},
    {std::string_view("ce2.cu2.simd:inputs", 19), 122, PortKind::Compute, 1, none, view(port_resources_209)},
    {std::string_view("ce2.cu2.simd:outputs", 20), 122, PortKind::Compute, 2, none, view(port_resources_210)},
    {std::string_view("ce2.cu2.sfu:inputs", 18), 123, PortKind::Compute, 1, none, view(port_resources_211)},
    {std::string_view("ce2.cu2.sfu:outputs", 19), 123, PortKind::Compute, 2, none, view(port_resources_212)},
    {std::string_view("ce2.cu2.shfl:inputs", 19), 124, PortKind::Compute, 1, none, view(port_resources_213)},
    {std::string_view("ce2.cu2.shfl:outputs", 20), 124, PortKind::Compute, 2, none, view(port_resources_214)},
    {std::string_view("ce2.cu2.tsm:data", 16), 125, PortKind::Storage, 3, 35, view(port_resources_215)},
    {std::string_view("ce2.cu2.kvd:data", 16), 126, PortKind::Storage, 3, 36, view(port_resources_216)},
    {std::string_view("ce2.cu2.register:data", 21), 127, PortKind::Storage, 3, 37, view(port_resources_217)},
    {std::string_view("ce2.to_cu2_tsm:src", 18), 128, PortKind::Link, 1, none, view(port_resources_218)},
    {std::string_view("ce2.to_cu2_tsm:dst", 18), 128, PortKind::Link, 2, none, view(port_resources_219)},
    {std::string_view("ce2.from_cu2_tsm:src", 20), 129, PortKind::Link, 1, none, view(port_resources_220)},
    {std::string_view("ce2.from_cu2_tsm:dst", 20), 129, PortKind::Link, 2, none, view(port_resources_221)},
    {std::string_view("ce2.to_cu2_kvd:src", 18), 130, PortKind::Link, 1, none, view(port_resources_222)},
    {std::string_view("ce2.to_cu2_kvd:dst", 18), 130, PortKind::Link, 2, none, view(port_resources_223)},
    {std::string_view("ce2.from_cu2_kvd:src", 20), 131, PortKind::Link, 1, none, view(port_resources_224)},
    {std::string_view("ce2.from_cu2_kvd:dst", 20), 131, PortKind::Link, 2, none, view(port_resources_225)},
    {std::string_view("ce2.cu3.cube:inputs", 19), 132, PortKind::Compute, 1, none, view(port_resources_226)},
    {std::string_view("ce2.cu3.cube:outputs", 20), 132, PortKind::Compute, 2, none, view(port_resources_227)},
    {std::string_view("ce2.cu3.simd:inputs", 19), 133, PortKind::Compute, 1, none, view(port_resources_228)},
    {std::string_view("ce2.cu3.simd:outputs", 20), 133, PortKind::Compute, 2, none, view(port_resources_229)},
    {std::string_view("ce2.cu3.sfu:inputs", 18), 134, PortKind::Compute, 1, none, view(port_resources_230)},
    {std::string_view("ce2.cu3.sfu:outputs", 19), 134, PortKind::Compute, 2, none, view(port_resources_231)},
    {std::string_view("ce2.cu3.shfl:inputs", 19), 135, PortKind::Compute, 1, none, view(port_resources_232)},
    {std::string_view("ce2.cu3.shfl:outputs", 20), 135, PortKind::Compute, 2, none, view(port_resources_233)},
    {std::string_view("ce2.cu3.tsm:data", 16), 136, PortKind::Storage, 3, 38, view(port_resources_234)},
    {std::string_view("ce2.cu3.kvd:data", 16), 137, PortKind::Storage, 3, 39, view(port_resources_235)},
    {std::string_view("ce2.cu3.register:data", 21), 138, PortKind::Storage, 3, 40, view(port_resources_236)},
    {std::string_view("ce2.to_cu3_tsm:src", 18), 139, PortKind::Link, 1, none, view(port_resources_237)},
    {std::string_view("ce2.to_cu3_tsm:dst", 18), 139, PortKind::Link, 2, none, view(port_resources_238)},
    {std::string_view("ce2.from_cu3_tsm:src", 20), 140, PortKind::Link, 1, none, view(port_resources_239)},
    {std::string_view("ce2.from_cu3_tsm:dst", 20), 140, PortKind::Link, 2, none, view(port_resources_240)},
    {std::string_view("ce2.to_cu3_kvd:src", 18), 141, PortKind::Link, 1, none, view(port_resources_241)},
    {std::string_view("ce2.to_cu3_kvd:dst", 18), 141, PortKind::Link, 2, none, view(port_resources_242)},
    {std::string_view("ce2.from_cu3_kvd:src", 20), 142, PortKind::Link, 1, none, view(port_resources_243)},
    {std::string_view("ce2.from_cu3_kvd:dst", 20), 142, PortKind::Link, 2, none, view(port_resources_244)},
    {std::string_view("to_ce2:src", 10), 143, PortKind::Link, 1, none, view(port_resources_245)},
    {std::string_view("to_ce2:dst", 10), 143, PortKind::Link, 2, none, view(port_resources_246)},
    {std::string_view("from_ce2:src", 12), 144, PortKind::Link, 1, none, view(port_resources_247)},
    {std::string_view("from_ce2:dst", 12), 144, PortKind::Link, 2, none, view(port_resources_248)},
    {std::string_view("ce3.l2:data", 11), 145, PortKind::Storage, 3, 41, view(port_resources_249)},
    {std::string_view("ce3.cu0.cube:inputs", 19), 146, PortKind::Compute, 1, none, view(port_resources_250)},
    {std::string_view("ce3.cu0.cube:outputs", 20), 146, PortKind::Compute, 2, none, view(port_resources_251)},
    {std::string_view("ce3.cu0.simd:inputs", 19), 147, PortKind::Compute, 1, none, view(port_resources_252)},
    {std::string_view("ce3.cu0.simd:outputs", 20), 147, PortKind::Compute, 2, none, view(port_resources_253)},
    {std::string_view("ce3.cu0.sfu:inputs", 18), 148, PortKind::Compute, 1, none, view(port_resources_254)},
    {std::string_view("ce3.cu0.sfu:outputs", 19), 148, PortKind::Compute, 2, none, view(port_resources_255)},
    {std::string_view("ce3.cu0.shfl:inputs", 19), 149, PortKind::Compute, 1, none, view(port_resources_256)},
    {std::string_view("ce3.cu0.shfl:outputs", 20), 149, PortKind::Compute, 2, none, view(port_resources_257)},
    {std::string_view("ce3.cu0.tsm:data", 16), 150, PortKind::Storage, 3, 42, view(port_resources_258)},
    {std::string_view("ce3.cu0.kvd:data", 16), 151, PortKind::Storage, 3, 43, view(port_resources_259)},
    {std::string_view("ce3.cu0.register:data", 21), 152, PortKind::Storage, 3, 44, view(port_resources_260)},
    {std::string_view("ce3.to_cu0_tsm:src", 18), 153, PortKind::Link, 1, none, view(port_resources_261)},
    {std::string_view("ce3.to_cu0_tsm:dst", 18), 153, PortKind::Link, 2, none, view(port_resources_262)},
    {std::string_view("ce3.from_cu0_tsm:src", 20), 154, PortKind::Link, 1, none, view(port_resources_263)},
    {std::string_view("ce3.from_cu0_tsm:dst", 20), 154, PortKind::Link, 2, none, view(port_resources_264)},
    {std::string_view("ce3.to_cu0_kvd:src", 18), 155, PortKind::Link, 1, none, view(port_resources_265)},
    {std::string_view("ce3.to_cu0_kvd:dst", 18), 155, PortKind::Link, 2, none, view(port_resources_266)},
    {std::string_view("ce3.from_cu0_kvd:src", 20), 156, PortKind::Link, 1, none, view(port_resources_267)},
    {std::string_view("ce3.from_cu0_kvd:dst", 20), 156, PortKind::Link, 2, none, view(port_resources_268)},
    {std::string_view("ce3.cu1.cube:inputs", 19), 157, PortKind::Compute, 1, none, view(port_resources_269)},
    {std::string_view("ce3.cu1.cube:outputs", 20), 157, PortKind::Compute, 2, none, view(port_resources_270)},
    {std::string_view("ce3.cu1.simd:inputs", 19), 158, PortKind::Compute, 1, none, view(port_resources_271)},
    {std::string_view("ce3.cu1.simd:outputs", 20), 158, PortKind::Compute, 2, none, view(port_resources_272)},
    {std::string_view("ce3.cu1.sfu:inputs", 18), 159, PortKind::Compute, 1, none, view(port_resources_273)},
    {std::string_view("ce3.cu1.sfu:outputs", 19), 159, PortKind::Compute, 2, none, view(port_resources_274)},
    {std::string_view("ce3.cu1.shfl:inputs", 19), 160, PortKind::Compute, 1, none, view(port_resources_275)},
    {std::string_view("ce3.cu1.shfl:outputs", 20), 160, PortKind::Compute, 2, none, view(port_resources_276)},
    {std::string_view("ce3.cu1.tsm:data", 16), 161, PortKind::Storage, 3, 45, view(port_resources_277)},
    {std::string_view("ce3.cu1.kvd:data", 16), 162, PortKind::Storage, 3, 46, view(port_resources_278)},
    {std::string_view("ce3.cu1.register:data", 21), 163, PortKind::Storage, 3, 47, view(port_resources_279)},
    {std::string_view("ce3.to_cu1_tsm:src", 18), 164, PortKind::Link, 1, none, view(port_resources_280)},
    {std::string_view("ce3.to_cu1_tsm:dst", 18), 164, PortKind::Link, 2, none, view(port_resources_281)},
    {std::string_view("ce3.from_cu1_tsm:src", 20), 165, PortKind::Link, 1, none, view(port_resources_282)},
    {std::string_view("ce3.from_cu1_tsm:dst", 20), 165, PortKind::Link, 2, none, view(port_resources_283)},
    {std::string_view("ce3.to_cu1_kvd:src", 18), 166, PortKind::Link, 1, none, view(port_resources_284)},
    {std::string_view("ce3.to_cu1_kvd:dst", 18), 166, PortKind::Link, 2, none, view(port_resources_285)},
    {std::string_view("ce3.from_cu1_kvd:src", 20), 167, PortKind::Link, 1, none, view(port_resources_286)},
    {std::string_view("ce3.from_cu1_kvd:dst", 20), 167, PortKind::Link, 2, none, view(port_resources_287)},
    {std::string_view("ce3.cu2.cube:inputs", 19), 168, PortKind::Compute, 1, none, view(port_resources_288)},
    {std::string_view("ce3.cu2.cube:outputs", 20), 168, PortKind::Compute, 2, none, view(port_resources_289)},
    {std::string_view("ce3.cu2.simd:inputs", 19), 169, PortKind::Compute, 1, none, view(port_resources_290)},
    {std::string_view("ce3.cu2.simd:outputs", 20), 169, PortKind::Compute, 2, none, view(port_resources_291)},
    {std::string_view("ce3.cu2.sfu:inputs", 18), 170, PortKind::Compute, 1, none, view(port_resources_292)},
    {std::string_view("ce3.cu2.sfu:outputs", 19), 170, PortKind::Compute, 2, none, view(port_resources_293)},
    {std::string_view("ce3.cu2.shfl:inputs", 19), 171, PortKind::Compute, 1, none, view(port_resources_294)},
    {std::string_view("ce3.cu2.shfl:outputs", 20), 171, PortKind::Compute, 2, none, view(port_resources_295)},
    {std::string_view("ce3.cu2.tsm:data", 16), 172, PortKind::Storage, 3, 48, view(port_resources_296)},
    {std::string_view("ce3.cu2.kvd:data", 16), 173, PortKind::Storage, 3, 49, view(port_resources_297)},
    {std::string_view("ce3.cu2.register:data", 21), 174, PortKind::Storage, 3, 50, view(port_resources_298)},
    {std::string_view("ce3.to_cu2_tsm:src", 18), 175, PortKind::Link, 1, none, view(port_resources_299)},
    {std::string_view("ce3.to_cu2_tsm:dst", 18), 175, PortKind::Link, 2, none, view(port_resources_300)},
    {std::string_view("ce3.from_cu2_tsm:src", 20), 176, PortKind::Link, 1, none, view(port_resources_301)},
    {std::string_view("ce3.from_cu2_tsm:dst", 20), 176, PortKind::Link, 2, none, view(port_resources_302)},
    {std::string_view("ce3.to_cu2_kvd:src", 18), 177, PortKind::Link, 1, none, view(port_resources_303)},
    {std::string_view("ce3.to_cu2_kvd:dst", 18), 177, PortKind::Link, 2, none, view(port_resources_304)},
    {std::string_view("ce3.from_cu2_kvd:src", 20), 178, PortKind::Link, 1, none, view(port_resources_305)},
    {std::string_view("ce3.from_cu2_kvd:dst", 20), 178, PortKind::Link, 2, none, view(port_resources_306)},
    {std::string_view("ce3.cu3.cube:inputs", 19), 179, PortKind::Compute, 1, none, view(port_resources_307)},
    {std::string_view("ce3.cu3.cube:outputs", 20), 179, PortKind::Compute, 2, none, view(port_resources_308)},
    {std::string_view("ce3.cu3.simd:inputs", 19), 180, PortKind::Compute, 1, none, view(port_resources_309)},
    {std::string_view("ce3.cu3.simd:outputs", 20), 180, PortKind::Compute, 2, none, view(port_resources_310)},
    {std::string_view("ce3.cu3.sfu:inputs", 18), 181, PortKind::Compute, 1, none, view(port_resources_311)},
    {std::string_view("ce3.cu3.sfu:outputs", 19), 181, PortKind::Compute, 2, none, view(port_resources_312)},
    {std::string_view("ce3.cu3.shfl:inputs", 19), 182, PortKind::Compute, 1, none, view(port_resources_313)},
    {std::string_view("ce3.cu3.shfl:outputs", 20), 182, PortKind::Compute, 2, none, view(port_resources_314)},
    {std::string_view("ce3.cu3.tsm:data", 16), 183, PortKind::Storage, 3, 51, view(port_resources_315)},
    {std::string_view("ce3.cu3.kvd:data", 16), 184, PortKind::Storage, 3, 52, view(port_resources_316)},
    {std::string_view("ce3.cu3.register:data", 21), 185, PortKind::Storage, 3, 53, view(port_resources_317)},
    {std::string_view("ce3.to_cu3_tsm:src", 18), 186, PortKind::Link, 1, none, view(port_resources_318)},
    {std::string_view("ce3.to_cu3_tsm:dst", 18), 186, PortKind::Link, 2, none, view(port_resources_319)},
    {std::string_view("ce3.from_cu3_tsm:src", 20), 187, PortKind::Link, 1, none, view(port_resources_320)},
    {std::string_view("ce3.from_cu3_tsm:dst", 20), 187, PortKind::Link, 2, none, view(port_resources_321)},
    {std::string_view("ce3.to_cu3_kvd:src", 18), 188, PortKind::Link, 1, none, view(port_resources_322)},
    {std::string_view("ce3.to_cu3_kvd:dst", 18), 188, PortKind::Link, 2, none, view(port_resources_323)},
    {std::string_view("ce3.from_cu3_kvd:src", 20), 189, PortKind::Link, 1, none, view(port_resources_324)},
    {std::string_view("ce3.from_cu3_kvd:dst", 20), 189, PortKind::Link, 2, none, view(port_resources_325)},
    {std::string_view("to_ce3:src", 10), 190, PortKind::Link, 1, none, view(port_resources_326)},
    {std::string_view("to_ce3:dst", 10), 190, PortKind::Link, 2, none, view(port_resources_327)},
    {std::string_view("from_ce3:src", 12), 191, PortKind::Link, 1, none, view(port_resources_328)},
    {std::string_view("from_ce3:dst", 12), 191, PortKind::Link, 2, none, view(port_resources_329)},
    {std::string_view("ce4.l2:data", 11), 192, PortKind::Storage, 3, 54, view(port_resources_330)},
    {std::string_view("ce4.cu0.cube:inputs", 19), 193, PortKind::Compute, 1, none, view(port_resources_331)},
    {std::string_view("ce4.cu0.cube:outputs", 20), 193, PortKind::Compute, 2, none, view(port_resources_332)},
    {std::string_view("ce4.cu0.simd:inputs", 19), 194, PortKind::Compute, 1, none, view(port_resources_333)},
    {std::string_view("ce4.cu0.simd:outputs", 20), 194, PortKind::Compute, 2, none, view(port_resources_334)},
    {std::string_view("ce4.cu0.sfu:inputs", 18), 195, PortKind::Compute, 1, none, view(port_resources_335)},
    {std::string_view("ce4.cu0.sfu:outputs", 19), 195, PortKind::Compute, 2, none, view(port_resources_336)},
    {std::string_view("ce4.cu0.shfl:inputs", 19), 196, PortKind::Compute, 1, none, view(port_resources_337)},
    {std::string_view("ce4.cu0.shfl:outputs", 20), 196, PortKind::Compute, 2, none, view(port_resources_338)},
    {std::string_view("ce4.cu0.tsm:data", 16), 197, PortKind::Storage, 3, 55, view(port_resources_339)},
    {std::string_view("ce4.cu0.kvd:data", 16), 198, PortKind::Storage, 3, 56, view(port_resources_340)},
    {std::string_view("ce4.cu0.register:data", 21), 199, PortKind::Storage, 3, 57, view(port_resources_341)},
    {std::string_view("ce4.to_cu0_tsm:src", 18), 200, PortKind::Link, 1, none, view(port_resources_342)},
    {std::string_view("ce4.to_cu0_tsm:dst", 18), 200, PortKind::Link, 2, none, view(port_resources_343)},
    {std::string_view("ce4.from_cu0_tsm:src", 20), 201, PortKind::Link, 1, none, view(port_resources_344)},
    {std::string_view("ce4.from_cu0_tsm:dst", 20), 201, PortKind::Link, 2, none, view(port_resources_345)},
    {std::string_view("ce4.to_cu0_kvd:src", 18), 202, PortKind::Link, 1, none, view(port_resources_346)},
    {std::string_view("ce4.to_cu0_kvd:dst", 18), 202, PortKind::Link, 2, none, view(port_resources_347)},
    {std::string_view("ce4.from_cu0_kvd:src", 20), 203, PortKind::Link, 1, none, view(port_resources_348)},
    {std::string_view("ce4.from_cu0_kvd:dst", 20), 203, PortKind::Link, 2, none, view(port_resources_349)},
    {std::string_view("ce4.cu1.cube:inputs", 19), 204, PortKind::Compute, 1, none, view(port_resources_350)},
    {std::string_view("ce4.cu1.cube:outputs", 20), 204, PortKind::Compute, 2, none, view(port_resources_351)},
    {std::string_view("ce4.cu1.simd:inputs", 19), 205, PortKind::Compute, 1, none, view(port_resources_352)},
    {std::string_view("ce4.cu1.simd:outputs", 20), 205, PortKind::Compute, 2, none, view(port_resources_353)},
    {std::string_view("ce4.cu1.sfu:inputs", 18), 206, PortKind::Compute, 1, none, view(port_resources_354)},
    {std::string_view("ce4.cu1.sfu:outputs", 19), 206, PortKind::Compute, 2, none, view(port_resources_355)},
    {std::string_view("ce4.cu1.shfl:inputs", 19), 207, PortKind::Compute, 1, none, view(port_resources_356)},
    {std::string_view("ce4.cu1.shfl:outputs", 20), 207, PortKind::Compute, 2, none, view(port_resources_357)},
    {std::string_view("ce4.cu1.tsm:data", 16), 208, PortKind::Storage, 3, 58, view(port_resources_358)},
    {std::string_view("ce4.cu1.kvd:data", 16), 209, PortKind::Storage, 3, 59, view(port_resources_359)},
    {std::string_view("ce4.cu1.register:data", 21), 210, PortKind::Storage, 3, 60, view(port_resources_360)},
    {std::string_view("ce4.to_cu1_tsm:src", 18), 211, PortKind::Link, 1, none, view(port_resources_361)},
    {std::string_view("ce4.to_cu1_tsm:dst", 18), 211, PortKind::Link, 2, none, view(port_resources_362)},
    {std::string_view("ce4.from_cu1_tsm:src", 20), 212, PortKind::Link, 1, none, view(port_resources_363)},
    {std::string_view("ce4.from_cu1_tsm:dst", 20), 212, PortKind::Link, 2, none, view(port_resources_364)},
    {std::string_view("ce4.to_cu1_kvd:src", 18), 213, PortKind::Link, 1, none, view(port_resources_365)},
    {std::string_view("ce4.to_cu1_kvd:dst", 18), 213, PortKind::Link, 2, none, view(port_resources_366)},
    {std::string_view("ce4.from_cu1_kvd:src", 20), 214, PortKind::Link, 1, none, view(port_resources_367)},
    {std::string_view("ce4.from_cu1_kvd:dst", 20), 214, PortKind::Link, 2, none, view(port_resources_368)},
    {std::string_view("ce4.cu2.cube:inputs", 19), 215, PortKind::Compute, 1, none, view(port_resources_369)},
    {std::string_view("ce4.cu2.cube:outputs", 20), 215, PortKind::Compute, 2, none, view(port_resources_370)},
    {std::string_view("ce4.cu2.simd:inputs", 19), 216, PortKind::Compute, 1, none, view(port_resources_371)},
    {std::string_view("ce4.cu2.simd:outputs", 20), 216, PortKind::Compute, 2, none, view(port_resources_372)},
    {std::string_view("ce4.cu2.sfu:inputs", 18), 217, PortKind::Compute, 1, none, view(port_resources_373)},
    {std::string_view("ce4.cu2.sfu:outputs", 19), 217, PortKind::Compute, 2, none, view(port_resources_374)},
    {std::string_view("ce4.cu2.shfl:inputs", 19), 218, PortKind::Compute, 1, none, view(port_resources_375)},
    {std::string_view("ce4.cu2.shfl:outputs", 20), 218, PortKind::Compute, 2, none, view(port_resources_376)},
    {std::string_view("ce4.cu2.tsm:data", 16), 219, PortKind::Storage, 3, 61, view(port_resources_377)},
    {std::string_view("ce4.cu2.kvd:data", 16), 220, PortKind::Storage, 3, 62, view(port_resources_378)},
    {std::string_view("ce4.cu2.register:data", 21), 221, PortKind::Storage, 3, 63, view(port_resources_379)},
    {std::string_view("ce4.to_cu2_tsm:src", 18), 222, PortKind::Link, 1, none, view(port_resources_380)},
    {std::string_view("ce4.to_cu2_tsm:dst", 18), 222, PortKind::Link, 2, none, view(port_resources_381)},
    {std::string_view("ce4.from_cu2_tsm:src", 20), 223, PortKind::Link, 1, none, view(port_resources_382)},
    {std::string_view("ce4.from_cu2_tsm:dst", 20), 223, PortKind::Link, 2, none, view(port_resources_383)},
    {std::string_view("ce4.to_cu2_kvd:src", 18), 224, PortKind::Link, 1, none, view(port_resources_384)},
    {std::string_view("ce4.to_cu2_kvd:dst", 18), 224, PortKind::Link, 2, none, view(port_resources_385)},
    {std::string_view("ce4.from_cu2_kvd:src", 20), 225, PortKind::Link, 1, none, view(port_resources_386)},
    {std::string_view("ce4.from_cu2_kvd:dst", 20), 225, PortKind::Link, 2, none, view(port_resources_387)},
    {std::string_view("ce4.cu3.cube:inputs", 19), 226, PortKind::Compute, 1, none, view(port_resources_388)},
    {std::string_view("ce4.cu3.cube:outputs", 20), 226, PortKind::Compute, 2, none, view(port_resources_389)},
    {std::string_view("ce4.cu3.simd:inputs", 19), 227, PortKind::Compute, 1, none, view(port_resources_390)},
    {std::string_view("ce4.cu3.simd:outputs", 20), 227, PortKind::Compute, 2, none, view(port_resources_391)},
    {std::string_view("ce4.cu3.sfu:inputs", 18), 228, PortKind::Compute, 1, none, view(port_resources_392)},
    {std::string_view("ce4.cu3.sfu:outputs", 19), 228, PortKind::Compute, 2, none, view(port_resources_393)},
    {std::string_view("ce4.cu3.shfl:inputs", 19), 229, PortKind::Compute, 1, none, view(port_resources_394)},
    {std::string_view("ce4.cu3.shfl:outputs", 20), 229, PortKind::Compute, 2, none, view(port_resources_395)},
    {std::string_view("ce4.cu3.tsm:data", 16), 230, PortKind::Storage, 3, 64, view(port_resources_396)},
    {std::string_view("ce4.cu3.kvd:data", 16), 231, PortKind::Storage, 3, 65, view(port_resources_397)},
    {std::string_view("ce4.cu3.register:data", 21), 232, PortKind::Storage, 3, 66, view(port_resources_398)},
    {std::string_view("ce4.to_cu3_tsm:src", 18), 233, PortKind::Link, 1, none, view(port_resources_399)},
    {std::string_view("ce4.to_cu3_tsm:dst", 18), 233, PortKind::Link, 2, none, view(port_resources_400)},
    {std::string_view("ce4.from_cu3_tsm:src", 20), 234, PortKind::Link, 1, none, view(port_resources_401)},
    {std::string_view("ce4.from_cu3_tsm:dst", 20), 234, PortKind::Link, 2, none, view(port_resources_402)},
    {std::string_view("ce4.to_cu3_kvd:src", 18), 235, PortKind::Link, 1, none, view(port_resources_403)},
    {std::string_view("ce4.to_cu3_kvd:dst", 18), 235, PortKind::Link, 2, none, view(port_resources_404)},
    {std::string_view("ce4.from_cu3_kvd:src", 20), 236, PortKind::Link, 1, none, view(port_resources_405)},
    {std::string_view("ce4.from_cu3_kvd:dst", 20), 236, PortKind::Link, 2, none, view(port_resources_406)},
    {std::string_view("to_ce4:src", 10), 237, PortKind::Link, 1, none, view(port_resources_407)},
    {std::string_view("to_ce4:dst", 10), 237, PortKind::Link, 2, none, view(port_resources_408)},
    {std::string_view("from_ce4:src", 12), 238, PortKind::Link, 1, none, view(port_resources_409)},
    {std::string_view("from_ce4:dst", 12), 238, PortKind::Link, 2, none, view(port_resources_410)},
    {std::string_view("ce5.l2:data", 11), 239, PortKind::Storage, 3, 67, view(port_resources_411)},
    {std::string_view("ce5.cu0.cube:inputs", 19), 240, PortKind::Compute, 1, none, view(port_resources_412)},
    {std::string_view("ce5.cu0.cube:outputs", 20), 240, PortKind::Compute, 2, none, view(port_resources_413)},
    {std::string_view("ce5.cu0.simd:inputs", 19), 241, PortKind::Compute, 1, none, view(port_resources_414)},
    {std::string_view("ce5.cu0.simd:outputs", 20), 241, PortKind::Compute, 2, none, view(port_resources_415)},
    {std::string_view("ce5.cu0.sfu:inputs", 18), 242, PortKind::Compute, 1, none, view(port_resources_416)},
    {std::string_view("ce5.cu0.sfu:outputs", 19), 242, PortKind::Compute, 2, none, view(port_resources_417)},
    {std::string_view("ce5.cu0.shfl:inputs", 19), 243, PortKind::Compute, 1, none, view(port_resources_418)},
    {std::string_view("ce5.cu0.shfl:outputs", 20), 243, PortKind::Compute, 2, none, view(port_resources_419)},
    {std::string_view("ce5.cu0.tsm:data", 16), 244, PortKind::Storage, 3, 68, view(port_resources_420)},
    {std::string_view("ce5.cu0.kvd:data", 16), 245, PortKind::Storage, 3, 69, view(port_resources_421)},
    {std::string_view("ce5.cu0.register:data", 21), 246, PortKind::Storage, 3, 70, view(port_resources_422)},
    {std::string_view("ce5.to_cu0_tsm:src", 18), 247, PortKind::Link, 1, none, view(port_resources_423)},
    {std::string_view("ce5.to_cu0_tsm:dst", 18), 247, PortKind::Link, 2, none, view(port_resources_424)},
    {std::string_view("ce5.from_cu0_tsm:src", 20), 248, PortKind::Link, 1, none, view(port_resources_425)},
    {std::string_view("ce5.from_cu0_tsm:dst", 20), 248, PortKind::Link, 2, none, view(port_resources_426)},
    {std::string_view("ce5.to_cu0_kvd:src", 18), 249, PortKind::Link, 1, none, view(port_resources_427)},
    {std::string_view("ce5.to_cu0_kvd:dst", 18), 249, PortKind::Link, 2, none, view(port_resources_428)},
    {std::string_view("ce5.from_cu0_kvd:src", 20), 250, PortKind::Link, 1, none, view(port_resources_429)},
    {std::string_view("ce5.from_cu0_kvd:dst", 20), 250, PortKind::Link, 2, none, view(port_resources_430)},
    {std::string_view("ce5.cu1.cube:inputs", 19), 251, PortKind::Compute, 1, none, view(port_resources_431)},
    {std::string_view("ce5.cu1.cube:outputs", 20), 251, PortKind::Compute, 2, none, view(port_resources_432)},
    {std::string_view("ce5.cu1.simd:inputs", 19), 252, PortKind::Compute, 1, none, view(port_resources_433)},
    {std::string_view("ce5.cu1.simd:outputs", 20), 252, PortKind::Compute, 2, none, view(port_resources_434)},
    {std::string_view("ce5.cu1.sfu:inputs", 18), 253, PortKind::Compute, 1, none, view(port_resources_435)},
    {std::string_view("ce5.cu1.sfu:outputs", 19), 253, PortKind::Compute, 2, none, view(port_resources_436)},
    {std::string_view("ce5.cu1.shfl:inputs", 19), 254, PortKind::Compute, 1, none, view(port_resources_437)},
    {std::string_view("ce5.cu1.shfl:outputs", 20), 254, PortKind::Compute, 2, none, view(port_resources_438)},
    {std::string_view("ce5.cu1.tsm:data", 16), 255, PortKind::Storage, 3, 71, view(port_resources_439)},
    {std::string_view("ce5.cu1.kvd:data", 16), 256, PortKind::Storage, 3, 72, view(port_resources_440)},
    {std::string_view("ce5.cu1.register:data", 21), 257, PortKind::Storage, 3, 73, view(port_resources_441)},
    {std::string_view("ce5.to_cu1_tsm:src", 18), 258, PortKind::Link, 1, none, view(port_resources_442)},
    {std::string_view("ce5.to_cu1_tsm:dst", 18), 258, PortKind::Link, 2, none, view(port_resources_443)},
    {std::string_view("ce5.from_cu1_tsm:src", 20), 259, PortKind::Link, 1, none, view(port_resources_444)},
    {std::string_view("ce5.from_cu1_tsm:dst", 20), 259, PortKind::Link, 2, none, view(port_resources_445)},
    {std::string_view("ce5.to_cu1_kvd:src", 18), 260, PortKind::Link, 1, none, view(port_resources_446)},
    {std::string_view("ce5.to_cu1_kvd:dst", 18), 260, PortKind::Link, 2, none, view(port_resources_447)},
    {std::string_view("ce5.from_cu1_kvd:src", 20), 261, PortKind::Link, 1, none, view(port_resources_448)},
    {std::string_view("ce5.from_cu1_kvd:dst", 20), 261, PortKind::Link, 2, none, view(port_resources_449)},
    {std::string_view("ce5.cu2.cube:inputs", 19), 262, PortKind::Compute, 1, none, view(port_resources_450)},
    {std::string_view("ce5.cu2.cube:outputs", 20), 262, PortKind::Compute, 2, none, view(port_resources_451)},
    {std::string_view("ce5.cu2.simd:inputs", 19), 263, PortKind::Compute, 1, none, view(port_resources_452)},
    {std::string_view("ce5.cu2.simd:outputs", 20), 263, PortKind::Compute, 2, none, view(port_resources_453)},
    {std::string_view("ce5.cu2.sfu:inputs", 18), 264, PortKind::Compute, 1, none, view(port_resources_454)},
    {std::string_view("ce5.cu2.sfu:outputs", 19), 264, PortKind::Compute, 2, none, view(port_resources_455)},
    {std::string_view("ce5.cu2.shfl:inputs", 19), 265, PortKind::Compute, 1, none, view(port_resources_456)},
    {std::string_view("ce5.cu2.shfl:outputs", 20), 265, PortKind::Compute, 2, none, view(port_resources_457)},
    {std::string_view("ce5.cu2.tsm:data", 16), 266, PortKind::Storage, 3, 74, view(port_resources_458)},
    {std::string_view("ce5.cu2.kvd:data", 16), 267, PortKind::Storage, 3, 75, view(port_resources_459)},
    {std::string_view("ce5.cu2.register:data", 21), 268, PortKind::Storage, 3, 76, view(port_resources_460)},
    {std::string_view("ce5.to_cu2_tsm:src", 18), 269, PortKind::Link, 1, none, view(port_resources_461)},
    {std::string_view("ce5.to_cu2_tsm:dst", 18), 269, PortKind::Link, 2, none, view(port_resources_462)},
    {std::string_view("ce5.from_cu2_tsm:src", 20), 270, PortKind::Link, 1, none, view(port_resources_463)},
    {std::string_view("ce5.from_cu2_tsm:dst", 20), 270, PortKind::Link, 2, none, view(port_resources_464)},
    {std::string_view("ce5.to_cu2_kvd:src", 18), 271, PortKind::Link, 1, none, view(port_resources_465)},
    {std::string_view("ce5.to_cu2_kvd:dst", 18), 271, PortKind::Link, 2, none, view(port_resources_466)},
    {std::string_view("ce5.from_cu2_kvd:src", 20), 272, PortKind::Link, 1, none, view(port_resources_467)},
    {std::string_view("ce5.from_cu2_kvd:dst", 20), 272, PortKind::Link, 2, none, view(port_resources_468)},
    {std::string_view("ce5.cu3.cube:inputs", 19), 273, PortKind::Compute, 1, none, view(port_resources_469)},
    {std::string_view("ce5.cu3.cube:outputs", 20), 273, PortKind::Compute, 2, none, view(port_resources_470)},
    {std::string_view("ce5.cu3.simd:inputs", 19), 274, PortKind::Compute, 1, none, view(port_resources_471)},
    {std::string_view("ce5.cu3.simd:outputs", 20), 274, PortKind::Compute, 2, none, view(port_resources_472)},
    {std::string_view("ce5.cu3.sfu:inputs", 18), 275, PortKind::Compute, 1, none, view(port_resources_473)},
    {std::string_view("ce5.cu3.sfu:outputs", 19), 275, PortKind::Compute, 2, none, view(port_resources_474)},
    {std::string_view("ce5.cu3.shfl:inputs", 19), 276, PortKind::Compute, 1, none, view(port_resources_475)},
    {std::string_view("ce5.cu3.shfl:outputs", 20), 276, PortKind::Compute, 2, none, view(port_resources_476)},
    {std::string_view("ce5.cu3.tsm:data", 16), 277, PortKind::Storage, 3, 77, view(port_resources_477)},
    {std::string_view("ce5.cu3.kvd:data", 16), 278, PortKind::Storage, 3, 78, view(port_resources_478)},
    {std::string_view("ce5.cu3.register:data", 21), 279, PortKind::Storage, 3, 79, view(port_resources_479)},
    {std::string_view("ce5.to_cu3_tsm:src", 18), 280, PortKind::Link, 1, none, view(port_resources_480)},
    {std::string_view("ce5.to_cu3_tsm:dst", 18), 280, PortKind::Link, 2, none, view(port_resources_481)},
    {std::string_view("ce5.from_cu3_tsm:src", 20), 281, PortKind::Link, 1, none, view(port_resources_482)},
    {std::string_view("ce5.from_cu3_tsm:dst", 20), 281, PortKind::Link, 2, none, view(port_resources_483)},
    {std::string_view("ce5.to_cu3_kvd:src", 18), 282, PortKind::Link, 1, none, view(port_resources_484)},
    {std::string_view("ce5.to_cu3_kvd:dst", 18), 282, PortKind::Link, 2, none, view(port_resources_485)},
    {std::string_view("ce5.from_cu3_kvd:src", 20), 283, PortKind::Link, 1, none, view(port_resources_486)},
    {std::string_view("ce5.from_cu3_kvd:dst", 20), 283, PortKind::Link, 2, none, view(port_resources_487)},
    {std::string_view("to_ce5:src", 10), 284, PortKind::Link, 1, none, view(port_resources_488)},
    {std::string_view("to_ce5:dst", 10), 284, PortKind::Link, 2, none, view(port_resources_489)},
    {std::string_view("from_ce5:src", 12), 285, PortKind::Link, 1, none, view(port_resources_490)},
    {std::string_view("from_ce5:dst", 12), 285, PortKind::Link, 2, none, view(port_resources_491)},
    {std::string_view("ce6.l2:data", 11), 286, PortKind::Storage, 3, 80, view(port_resources_492)},
    {std::string_view("ce6.cu0.cube:inputs", 19), 287, PortKind::Compute, 1, none, view(port_resources_493)},
    {std::string_view("ce6.cu0.cube:outputs", 20), 287, PortKind::Compute, 2, none, view(port_resources_494)},
    {std::string_view("ce6.cu0.simd:inputs", 19), 288, PortKind::Compute, 1, none, view(port_resources_495)},
    {std::string_view("ce6.cu0.simd:outputs", 20), 288, PortKind::Compute, 2, none, view(port_resources_496)},
    {std::string_view("ce6.cu0.sfu:inputs", 18), 289, PortKind::Compute, 1, none, view(port_resources_497)},
    {std::string_view("ce6.cu0.sfu:outputs", 19), 289, PortKind::Compute, 2, none, view(port_resources_498)},
    {std::string_view("ce6.cu0.shfl:inputs", 19), 290, PortKind::Compute, 1, none, view(port_resources_499)},
    {std::string_view("ce6.cu0.shfl:outputs", 20), 290, PortKind::Compute, 2, none, view(port_resources_500)},
    {std::string_view("ce6.cu0.tsm:data", 16), 291, PortKind::Storage, 3, 81, view(port_resources_501)},
    {std::string_view("ce6.cu0.kvd:data", 16), 292, PortKind::Storage, 3, 82, view(port_resources_502)},
    {std::string_view("ce6.cu0.register:data", 21), 293, PortKind::Storage, 3, 83, view(port_resources_503)},
    {std::string_view("ce6.to_cu0_tsm:src", 18), 294, PortKind::Link, 1, none, view(port_resources_504)},
    {std::string_view("ce6.to_cu0_tsm:dst", 18), 294, PortKind::Link, 2, none, view(port_resources_505)},
    {std::string_view("ce6.from_cu0_tsm:src", 20), 295, PortKind::Link, 1, none, view(port_resources_506)},
    {std::string_view("ce6.from_cu0_tsm:dst", 20), 295, PortKind::Link, 2, none, view(port_resources_507)},
    {std::string_view("ce6.to_cu0_kvd:src", 18), 296, PortKind::Link, 1, none, view(port_resources_508)},
    {std::string_view("ce6.to_cu0_kvd:dst", 18), 296, PortKind::Link, 2, none, view(port_resources_509)},
    {std::string_view("ce6.from_cu0_kvd:src", 20), 297, PortKind::Link, 1, none, view(port_resources_510)},
    {std::string_view("ce6.from_cu0_kvd:dst", 20), 297, PortKind::Link, 2, none, view(port_resources_511)},
    {std::string_view("ce6.cu1.cube:inputs", 19), 298, PortKind::Compute, 1, none, view(port_resources_512)},
    {std::string_view("ce6.cu1.cube:outputs", 20), 298, PortKind::Compute, 2, none, view(port_resources_513)},
    {std::string_view("ce6.cu1.simd:inputs", 19), 299, PortKind::Compute, 1, none, view(port_resources_514)},
    {std::string_view("ce6.cu1.simd:outputs", 20), 299, PortKind::Compute, 2, none, view(port_resources_515)},
    {std::string_view("ce6.cu1.sfu:inputs", 18), 300, PortKind::Compute, 1, none, view(port_resources_516)},
    {std::string_view("ce6.cu1.sfu:outputs", 19), 300, PortKind::Compute, 2, none, view(port_resources_517)},
    {std::string_view("ce6.cu1.shfl:inputs", 19), 301, PortKind::Compute, 1, none, view(port_resources_518)},
    {std::string_view("ce6.cu1.shfl:outputs", 20), 301, PortKind::Compute, 2, none, view(port_resources_519)},
    {std::string_view("ce6.cu1.tsm:data", 16), 302, PortKind::Storage, 3, 84, view(port_resources_520)},
    {std::string_view("ce6.cu1.kvd:data", 16), 303, PortKind::Storage, 3, 85, view(port_resources_521)},
    {std::string_view("ce6.cu1.register:data", 21), 304, PortKind::Storage, 3, 86, view(port_resources_522)},
    {std::string_view("ce6.to_cu1_tsm:src", 18), 305, PortKind::Link, 1, none, view(port_resources_523)},
    {std::string_view("ce6.to_cu1_tsm:dst", 18), 305, PortKind::Link, 2, none, view(port_resources_524)},
    {std::string_view("ce6.from_cu1_tsm:src", 20), 306, PortKind::Link, 1, none, view(port_resources_525)},
    {std::string_view("ce6.from_cu1_tsm:dst", 20), 306, PortKind::Link, 2, none, view(port_resources_526)},
    {std::string_view("ce6.to_cu1_kvd:src", 18), 307, PortKind::Link, 1, none, view(port_resources_527)},
    {std::string_view("ce6.to_cu1_kvd:dst", 18), 307, PortKind::Link, 2, none, view(port_resources_528)},
    {std::string_view("ce6.from_cu1_kvd:src", 20), 308, PortKind::Link, 1, none, view(port_resources_529)},
    {std::string_view("ce6.from_cu1_kvd:dst", 20), 308, PortKind::Link, 2, none, view(port_resources_530)},
    {std::string_view("ce6.cu2.cube:inputs", 19), 309, PortKind::Compute, 1, none, view(port_resources_531)},
    {std::string_view("ce6.cu2.cube:outputs", 20), 309, PortKind::Compute, 2, none, view(port_resources_532)},
    {std::string_view("ce6.cu2.simd:inputs", 19), 310, PortKind::Compute, 1, none, view(port_resources_533)},
    {std::string_view("ce6.cu2.simd:outputs", 20), 310, PortKind::Compute, 2, none, view(port_resources_534)},
    {std::string_view("ce6.cu2.sfu:inputs", 18), 311, PortKind::Compute, 1, none, view(port_resources_535)},
    {std::string_view("ce6.cu2.sfu:outputs", 19), 311, PortKind::Compute, 2, none, view(port_resources_536)},
    {std::string_view("ce6.cu2.shfl:inputs", 19), 312, PortKind::Compute, 1, none, view(port_resources_537)},
    {std::string_view("ce6.cu2.shfl:outputs", 20), 312, PortKind::Compute, 2, none, view(port_resources_538)},
    {std::string_view("ce6.cu2.tsm:data", 16), 313, PortKind::Storage, 3, 87, view(port_resources_539)},
    {std::string_view("ce6.cu2.kvd:data", 16), 314, PortKind::Storage, 3, 88, view(port_resources_540)},
    {std::string_view("ce6.cu2.register:data", 21), 315, PortKind::Storage, 3, 89, view(port_resources_541)},
    {std::string_view("ce6.to_cu2_tsm:src", 18), 316, PortKind::Link, 1, none, view(port_resources_542)},
    {std::string_view("ce6.to_cu2_tsm:dst", 18), 316, PortKind::Link, 2, none, view(port_resources_543)},
    {std::string_view("ce6.from_cu2_tsm:src", 20), 317, PortKind::Link, 1, none, view(port_resources_544)},
    {std::string_view("ce6.from_cu2_tsm:dst", 20), 317, PortKind::Link, 2, none, view(port_resources_545)},
    {std::string_view("ce6.to_cu2_kvd:src", 18), 318, PortKind::Link, 1, none, view(port_resources_546)},
    {std::string_view("ce6.to_cu2_kvd:dst", 18), 318, PortKind::Link, 2, none, view(port_resources_547)},
    {std::string_view("ce6.from_cu2_kvd:src", 20), 319, PortKind::Link, 1, none, view(port_resources_548)},
    {std::string_view("ce6.from_cu2_kvd:dst", 20), 319, PortKind::Link, 2, none, view(port_resources_549)},
    {std::string_view("ce6.cu3.cube:inputs", 19), 320, PortKind::Compute, 1, none, view(port_resources_550)},
    {std::string_view("ce6.cu3.cube:outputs", 20), 320, PortKind::Compute, 2, none, view(port_resources_551)},
    {std::string_view("ce6.cu3.simd:inputs", 19), 321, PortKind::Compute, 1, none, view(port_resources_552)},
    {std::string_view("ce6.cu3.simd:outputs", 20), 321, PortKind::Compute, 2, none, view(port_resources_553)},
    {std::string_view("ce6.cu3.sfu:inputs", 18), 322, PortKind::Compute, 1, none, view(port_resources_554)},
    {std::string_view("ce6.cu3.sfu:outputs", 19), 322, PortKind::Compute, 2, none, view(port_resources_555)},
    {std::string_view("ce6.cu3.shfl:inputs", 19), 323, PortKind::Compute, 1, none, view(port_resources_556)},
    {std::string_view("ce6.cu3.shfl:outputs", 20), 323, PortKind::Compute, 2, none, view(port_resources_557)},
    {std::string_view("ce6.cu3.tsm:data", 16), 324, PortKind::Storage, 3, 90, view(port_resources_558)},
    {std::string_view("ce6.cu3.kvd:data", 16), 325, PortKind::Storage, 3, 91, view(port_resources_559)},
    {std::string_view("ce6.cu3.register:data", 21), 326, PortKind::Storage, 3, 92, view(port_resources_560)},
    {std::string_view("ce6.to_cu3_tsm:src", 18), 327, PortKind::Link, 1, none, view(port_resources_561)},
    {std::string_view("ce6.to_cu3_tsm:dst", 18), 327, PortKind::Link, 2, none, view(port_resources_562)},
    {std::string_view("ce6.from_cu3_tsm:src", 20), 328, PortKind::Link, 1, none, view(port_resources_563)},
    {std::string_view("ce6.from_cu3_tsm:dst", 20), 328, PortKind::Link, 2, none, view(port_resources_564)},
    {std::string_view("ce6.to_cu3_kvd:src", 18), 329, PortKind::Link, 1, none, view(port_resources_565)},
    {std::string_view("ce6.to_cu3_kvd:dst", 18), 329, PortKind::Link, 2, none, view(port_resources_566)},
    {std::string_view("ce6.from_cu3_kvd:src", 20), 330, PortKind::Link, 1, none, view(port_resources_567)},
    {std::string_view("ce6.from_cu3_kvd:dst", 20), 330, PortKind::Link, 2, none, view(port_resources_568)},
    {std::string_view("to_ce6:src", 10), 331, PortKind::Link, 1, none, view(port_resources_569)},
    {std::string_view("to_ce6:dst", 10), 331, PortKind::Link, 2, none, view(port_resources_570)},
    {std::string_view("from_ce6:src", 12), 332, PortKind::Link, 1, none, view(port_resources_571)},
    {std::string_view("from_ce6:dst", 12), 332, PortKind::Link, 2, none, view(port_resources_572)},
    {std::string_view("ce7.l2:data", 11), 333, PortKind::Storage, 3, 93, view(port_resources_573)},
    {std::string_view("ce7.cu0.cube:inputs", 19), 334, PortKind::Compute, 1, none, view(port_resources_574)},
    {std::string_view("ce7.cu0.cube:outputs", 20), 334, PortKind::Compute, 2, none, view(port_resources_575)},
    {std::string_view("ce7.cu0.simd:inputs", 19), 335, PortKind::Compute, 1, none, view(port_resources_576)},
    {std::string_view("ce7.cu0.simd:outputs", 20), 335, PortKind::Compute, 2, none, view(port_resources_577)},
    {std::string_view("ce7.cu0.sfu:inputs", 18), 336, PortKind::Compute, 1, none, view(port_resources_578)},
    {std::string_view("ce7.cu0.sfu:outputs", 19), 336, PortKind::Compute, 2, none, view(port_resources_579)},
    {std::string_view("ce7.cu0.shfl:inputs", 19), 337, PortKind::Compute, 1, none, view(port_resources_580)},
    {std::string_view("ce7.cu0.shfl:outputs", 20), 337, PortKind::Compute, 2, none, view(port_resources_581)},
    {std::string_view("ce7.cu0.tsm:data", 16), 338, PortKind::Storage, 3, 94, view(port_resources_582)},
    {std::string_view("ce7.cu0.kvd:data", 16), 339, PortKind::Storage, 3, 95, view(port_resources_583)},
    {std::string_view("ce7.cu0.register:data", 21), 340, PortKind::Storage, 3, 96, view(port_resources_584)},
    {std::string_view("ce7.to_cu0_tsm:src", 18), 341, PortKind::Link, 1, none, view(port_resources_585)},
    {std::string_view("ce7.to_cu0_tsm:dst", 18), 341, PortKind::Link, 2, none, view(port_resources_586)},
    {std::string_view("ce7.from_cu0_tsm:src", 20), 342, PortKind::Link, 1, none, view(port_resources_587)},
    {std::string_view("ce7.from_cu0_tsm:dst", 20), 342, PortKind::Link, 2, none, view(port_resources_588)},
    {std::string_view("ce7.to_cu0_kvd:src", 18), 343, PortKind::Link, 1, none, view(port_resources_589)},
    {std::string_view("ce7.to_cu0_kvd:dst", 18), 343, PortKind::Link, 2, none, view(port_resources_590)},
    {std::string_view("ce7.from_cu0_kvd:src", 20), 344, PortKind::Link, 1, none, view(port_resources_591)},
    {std::string_view("ce7.from_cu0_kvd:dst", 20), 344, PortKind::Link, 2, none, view(port_resources_592)},
    {std::string_view("ce7.cu1.cube:inputs", 19), 345, PortKind::Compute, 1, none, view(port_resources_593)},
    {std::string_view("ce7.cu1.cube:outputs", 20), 345, PortKind::Compute, 2, none, view(port_resources_594)},
    {std::string_view("ce7.cu1.simd:inputs", 19), 346, PortKind::Compute, 1, none, view(port_resources_595)},
    {std::string_view("ce7.cu1.simd:outputs", 20), 346, PortKind::Compute, 2, none, view(port_resources_596)},
    {std::string_view("ce7.cu1.sfu:inputs", 18), 347, PortKind::Compute, 1, none, view(port_resources_597)},
    {std::string_view("ce7.cu1.sfu:outputs", 19), 347, PortKind::Compute, 2, none, view(port_resources_598)},
    {std::string_view("ce7.cu1.shfl:inputs", 19), 348, PortKind::Compute, 1, none, view(port_resources_599)},
    {std::string_view("ce7.cu1.shfl:outputs", 20), 348, PortKind::Compute, 2, none, view(port_resources_600)},
    {std::string_view("ce7.cu1.tsm:data", 16), 349, PortKind::Storage, 3, 97, view(port_resources_601)},
    {std::string_view("ce7.cu1.kvd:data", 16), 350, PortKind::Storage, 3, 98, view(port_resources_602)},
    {std::string_view("ce7.cu1.register:data", 21), 351, PortKind::Storage, 3, 99, view(port_resources_603)},
    {std::string_view("ce7.to_cu1_tsm:src", 18), 352, PortKind::Link, 1, none, view(port_resources_604)},
    {std::string_view("ce7.to_cu1_tsm:dst", 18), 352, PortKind::Link, 2, none, view(port_resources_605)},
    {std::string_view("ce7.from_cu1_tsm:src", 20), 353, PortKind::Link, 1, none, view(port_resources_606)},
    {std::string_view("ce7.from_cu1_tsm:dst", 20), 353, PortKind::Link, 2, none, view(port_resources_607)},
    {std::string_view("ce7.to_cu1_kvd:src", 18), 354, PortKind::Link, 1, none, view(port_resources_608)},
    {std::string_view("ce7.to_cu1_kvd:dst", 18), 354, PortKind::Link, 2, none, view(port_resources_609)},
    {std::string_view("ce7.from_cu1_kvd:src", 20), 355, PortKind::Link, 1, none, view(port_resources_610)},
    {std::string_view("ce7.from_cu1_kvd:dst", 20), 355, PortKind::Link, 2, none, view(port_resources_611)},
    {std::string_view("ce7.cu2.cube:inputs", 19), 356, PortKind::Compute, 1, none, view(port_resources_612)},
    {std::string_view("ce7.cu2.cube:outputs", 20), 356, PortKind::Compute, 2, none, view(port_resources_613)},
    {std::string_view("ce7.cu2.simd:inputs", 19), 357, PortKind::Compute, 1, none, view(port_resources_614)},
    {std::string_view("ce7.cu2.simd:outputs", 20), 357, PortKind::Compute, 2, none, view(port_resources_615)},
    {std::string_view("ce7.cu2.sfu:inputs", 18), 358, PortKind::Compute, 1, none, view(port_resources_616)},
    {std::string_view("ce7.cu2.sfu:outputs", 19), 358, PortKind::Compute, 2, none, view(port_resources_617)},
    {std::string_view("ce7.cu2.shfl:inputs", 19), 359, PortKind::Compute, 1, none, view(port_resources_618)},
    {std::string_view("ce7.cu2.shfl:outputs", 20), 359, PortKind::Compute, 2, none, view(port_resources_619)},
    {std::string_view("ce7.cu2.tsm:data", 16), 360, PortKind::Storage, 3, 100, view(port_resources_620)},
    {std::string_view("ce7.cu2.kvd:data", 16), 361, PortKind::Storage, 3, 101, view(port_resources_621)},
    {std::string_view("ce7.cu2.register:data", 21), 362, PortKind::Storage, 3, 102, view(port_resources_622)},
    {std::string_view("ce7.to_cu2_tsm:src", 18), 363, PortKind::Link, 1, none, view(port_resources_623)},
    {std::string_view("ce7.to_cu2_tsm:dst", 18), 363, PortKind::Link, 2, none, view(port_resources_624)},
    {std::string_view("ce7.from_cu2_tsm:src", 20), 364, PortKind::Link, 1, none, view(port_resources_625)},
    {std::string_view("ce7.from_cu2_tsm:dst", 20), 364, PortKind::Link, 2, none, view(port_resources_626)},
    {std::string_view("ce7.to_cu2_kvd:src", 18), 365, PortKind::Link, 1, none, view(port_resources_627)},
    {std::string_view("ce7.to_cu2_kvd:dst", 18), 365, PortKind::Link, 2, none, view(port_resources_628)},
    {std::string_view("ce7.from_cu2_kvd:src", 20), 366, PortKind::Link, 1, none, view(port_resources_629)},
    {std::string_view("ce7.from_cu2_kvd:dst", 20), 366, PortKind::Link, 2, none, view(port_resources_630)},
    {std::string_view("ce7.cu3.cube:inputs", 19), 367, PortKind::Compute, 1, none, view(port_resources_631)},
    {std::string_view("ce7.cu3.cube:outputs", 20), 367, PortKind::Compute, 2, none, view(port_resources_632)},
    {std::string_view("ce7.cu3.simd:inputs", 19), 368, PortKind::Compute, 1, none, view(port_resources_633)},
    {std::string_view("ce7.cu3.simd:outputs", 20), 368, PortKind::Compute, 2, none, view(port_resources_634)},
    {std::string_view("ce7.cu3.sfu:inputs", 18), 369, PortKind::Compute, 1, none, view(port_resources_635)},
    {std::string_view("ce7.cu3.sfu:outputs", 19), 369, PortKind::Compute, 2, none, view(port_resources_636)},
    {std::string_view("ce7.cu3.shfl:inputs", 19), 370, PortKind::Compute, 1, none, view(port_resources_637)},
    {std::string_view("ce7.cu3.shfl:outputs", 20), 370, PortKind::Compute, 2, none, view(port_resources_638)},
    {std::string_view("ce7.cu3.tsm:data", 16), 371, PortKind::Storage, 3, 103, view(port_resources_639)},
    {std::string_view("ce7.cu3.kvd:data", 16), 372, PortKind::Storage, 3, 104, view(port_resources_640)},
    {std::string_view("ce7.cu3.register:data", 21), 373, PortKind::Storage, 3, 105, view(port_resources_641)},
    {std::string_view("ce7.to_cu3_tsm:src", 18), 374, PortKind::Link, 1, none, view(port_resources_642)},
    {std::string_view("ce7.to_cu3_tsm:dst", 18), 374, PortKind::Link, 2, none, view(port_resources_643)},
    {std::string_view("ce7.from_cu3_tsm:src", 20), 375, PortKind::Link, 1, none, view(port_resources_644)},
    {std::string_view("ce7.from_cu3_tsm:dst", 20), 375, PortKind::Link, 2, none, view(port_resources_645)},
    {std::string_view("ce7.to_cu3_kvd:src", 18), 376, PortKind::Link, 1, none, view(port_resources_646)},
    {std::string_view("ce7.to_cu3_kvd:dst", 18), 376, PortKind::Link, 2, none, view(port_resources_647)},
    {std::string_view("ce7.from_cu3_kvd:src", 20), 377, PortKind::Link, 1, none, view(port_resources_648)},
    {std::string_view("ce7.from_cu3_kvd:dst", 20), 377, PortKind::Link, 2, none, view(port_resources_649)},
    {std::string_view("to_ce7:src", 10), 378, PortKind::Link, 1, none, view(port_resources_650)},
    {std::string_view("to_ce7:dst", 10), 378, PortKind::Link, 2, none, view(port_resources_651)},
    {std::string_view("from_ce7:src", 12), 379, PortKind::Link, 1, none, view(port_resources_652)},
    {std::string_view("from_ce7:dst", 12), 379, PortKind::Link, 2, none, view(port_resources_653)},
    {std::string_view("ce8.l2:data", 11), 380, PortKind::Storage, 3, 106, view(port_resources_654)},
    {std::string_view("ce8.cu0.cube:inputs", 19), 381, PortKind::Compute, 1, none, view(port_resources_655)},
    {std::string_view("ce8.cu0.cube:outputs", 20), 381, PortKind::Compute, 2, none, view(port_resources_656)},
    {std::string_view("ce8.cu0.simd:inputs", 19), 382, PortKind::Compute, 1, none, view(port_resources_657)},
    {std::string_view("ce8.cu0.simd:outputs", 20), 382, PortKind::Compute, 2, none, view(port_resources_658)},
    {std::string_view("ce8.cu0.sfu:inputs", 18), 383, PortKind::Compute, 1, none, view(port_resources_659)},
    {std::string_view("ce8.cu0.sfu:outputs", 19), 383, PortKind::Compute, 2, none, view(port_resources_660)},
    {std::string_view("ce8.cu0.shfl:inputs", 19), 384, PortKind::Compute, 1, none, view(port_resources_661)},
    {std::string_view("ce8.cu0.shfl:outputs", 20), 384, PortKind::Compute, 2, none, view(port_resources_662)},
    {std::string_view("ce8.cu0.tsm:data", 16), 385, PortKind::Storage, 3, 107, view(port_resources_663)},
    {std::string_view("ce8.cu0.kvd:data", 16), 386, PortKind::Storage, 3, 108, view(port_resources_664)},
    {std::string_view("ce8.cu0.register:data", 21), 387, PortKind::Storage, 3, 109, view(port_resources_665)},
    {std::string_view("ce8.to_cu0_tsm:src", 18), 388, PortKind::Link, 1, none, view(port_resources_666)},
    {std::string_view("ce8.to_cu0_tsm:dst", 18), 388, PortKind::Link, 2, none, view(port_resources_667)},
    {std::string_view("ce8.from_cu0_tsm:src", 20), 389, PortKind::Link, 1, none, view(port_resources_668)},
    {std::string_view("ce8.from_cu0_tsm:dst", 20), 389, PortKind::Link, 2, none, view(port_resources_669)},
    {std::string_view("ce8.to_cu0_kvd:src", 18), 390, PortKind::Link, 1, none, view(port_resources_670)},
    {std::string_view("ce8.to_cu0_kvd:dst", 18), 390, PortKind::Link, 2, none, view(port_resources_671)},
    {std::string_view("ce8.from_cu0_kvd:src", 20), 391, PortKind::Link, 1, none, view(port_resources_672)},
    {std::string_view("ce8.from_cu0_kvd:dst", 20), 391, PortKind::Link, 2, none, view(port_resources_673)},
    {std::string_view("ce8.cu1.cube:inputs", 19), 392, PortKind::Compute, 1, none, view(port_resources_674)},
    {std::string_view("ce8.cu1.cube:outputs", 20), 392, PortKind::Compute, 2, none, view(port_resources_675)},
    {std::string_view("ce8.cu1.simd:inputs", 19), 393, PortKind::Compute, 1, none, view(port_resources_676)},
    {std::string_view("ce8.cu1.simd:outputs", 20), 393, PortKind::Compute, 2, none, view(port_resources_677)},
    {std::string_view("ce8.cu1.sfu:inputs", 18), 394, PortKind::Compute, 1, none, view(port_resources_678)},
    {std::string_view("ce8.cu1.sfu:outputs", 19), 394, PortKind::Compute, 2, none, view(port_resources_679)},
    {std::string_view("ce8.cu1.shfl:inputs", 19), 395, PortKind::Compute, 1, none, view(port_resources_680)},
    {std::string_view("ce8.cu1.shfl:outputs", 20), 395, PortKind::Compute, 2, none, view(port_resources_681)},
    {std::string_view("ce8.cu1.tsm:data", 16), 396, PortKind::Storage, 3, 110, view(port_resources_682)},
    {std::string_view("ce8.cu1.kvd:data", 16), 397, PortKind::Storage, 3, 111, view(port_resources_683)},
    {std::string_view("ce8.cu1.register:data", 21), 398, PortKind::Storage, 3, 112, view(port_resources_684)},
    {std::string_view("ce8.to_cu1_tsm:src", 18), 399, PortKind::Link, 1, none, view(port_resources_685)},
    {std::string_view("ce8.to_cu1_tsm:dst", 18), 399, PortKind::Link, 2, none, view(port_resources_686)},
    {std::string_view("ce8.from_cu1_tsm:src", 20), 400, PortKind::Link, 1, none, view(port_resources_687)},
    {std::string_view("ce8.from_cu1_tsm:dst", 20), 400, PortKind::Link, 2, none, view(port_resources_688)},
    {std::string_view("ce8.to_cu1_kvd:src", 18), 401, PortKind::Link, 1, none, view(port_resources_689)},
    {std::string_view("ce8.to_cu1_kvd:dst", 18), 401, PortKind::Link, 2, none, view(port_resources_690)},
    {std::string_view("ce8.from_cu1_kvd:src", 20), 402, PortKind::Link, 1, none, view(port_resources_691)},
    {std::string_view("ce8.from_cu1_kvd:dst", 20), 402, PortKind::Link, 2, none, view(port_resources_692)},
    {std::string_view("ce8.cu2.cube:inputs", 19), 403, PortKind::Compute, 1, none, view(port_resources_693)},
    {std::string_view("ce8.cu2.cube:outputs", 20), 403, PortKind::Compute, 2, none, view(port_resources_694)},
    {std::string_view("ce8.cu2.simd:inputs", 19), 404, PortKind::Compute, 1, none, view(port_resources_695)},
    {std::string_view("ce8.cu2.simd:outputs", 20), 404, PortKind::Compute, 2, none, view(port_resources_696)},
    {std::string_view("ce8.cu2.sfu:inputs", 18), 405, PortKind::Compute, 1, none, view(port_resources_697)},
    {std::string_view("ce8.cu2.sfu:outputs", 19), 405, PortKind::Compute, 2, none, view(port_resources_698)},
    {std::string_view("ce8.cu2.shfl:inputs", 19), 406, PortKind::Compute, 1, none, view(port_resources_699)},
    {std::string_view("ce8.cu2.shfl:outputs", 20), 406, PortKind::Compute, 2, none, view(port_resources_700)},
    {std::string_view("ce8.cu2.tsm:data", 16), 407, PortKind::Storage, 3, 113, view(port_resources_701)},
    {std::string_view("ce8.cu2.kvd:data", 16), 408, PortKind::Storage, 3, 114, view(port_resources_702)},
    {std::string_view("ce8.cu2.register:data", 21), 409, PortKind::Storage, 3, 115, view(port_resources_703)},
    {std::string_view("ce8.to_cu2_tsm:src", 18), 410, PortKind::Link, 1, none, view(port_resources_704)},
    {std::string_view("ce8.to_cu2_tsm:dst", 18), 410, PortKind::Link, 2, none, view(port_resources_705)},
    {std::string_view("ce8.from_cu2_tsm:src", 20), 411, PortKind::Link, 1, none, view(port_resources_706)},
    {std::string_view("ce8.from_cu2_tsm:dst", 20), 411, PortKind::Link, 2, none, view(port_resources_707)},
    {std::string_view("ce8.to_cu2_kvd:src", 18), 412, PortKind::Link, 1, none, view(port_resources_708)},
    {std::string_view("ce8.to_cu2_kvd:dst", 18), 412, PortKind::Link, 2, none, view(port_resources_709)},
    {std::string_view("ce8.from_cu2_kvd:src", 20), 413, PortKind::Link, 1, none, view(port_resources_710)},
    {std::string_view("ce8.from_cu2_kvd:dst", 20), 413, PortKind::Link, 2, none, view(port_resources_711)},
    {std::string_view("ce8.cu3.cube:inputs", 19), 414, PortKind::Compute, 1, none, view(port_resources_712)},
    {std::string_view("ce8.cu3.cube:outputs", 20), 414, PortKind::Compute, 2, none, view(port_resources_713)},
    {std::string_view("ce8.cu3.simd:inputs", 19), 415, PortKind::Compute, 1, none, view(port_resources_714)},
    {std::string_view("ce8.cu3.simd:outputs", 20), 415, PortKind::Compute, 2, none, view(port_resources_715)},
    {std::string_view("ce8.cu3.sfu:inputs", 18), 416, PortKind::Compute, 1, none, view(port_resources_716)},
    {std::string_view("ce8.cu3.sfu:outputs", 19), 416, PortKind::Compute, 2, none, view(port_resources_717)},
    {std::string_view("ce8.cu3.shfl:inputs", 19), 417, PortKind::Compute, 1, none, view(port_resources_718)},
    {std::string_view("ce8.cu3.shfl:outputs", 20), 417, PortKind::Compute, 2, none, view(port_resources_719)},
    {std::string_view("ce8.cu3.tsm:data", 16), 418, PortKind::Storage, 3, 116, view(port_resources_720)},
    {std::string_view("ce8.cu3.kvd:data", 16), 419, PortKind::Storage, 3, 117, view(port_resources_721)},
    {std::string_view("ce8.cu3.register:data", 21), 420, PortKind::Storage, 3, 118, view(port_resources_722)},
    {std::string_view("ce8.to_cu3_tsm:src", 18), 421, PortKind::Link, 1, none, view(port_resources_723)},
    {std::string_view("ce8.to_cu3_tsm:dst", 18), 421, PortKind::Link, 2, none, view(port_resources_724)},
    {std::string_view("ce8.from_cu3_tsm:src", 20), 422, PortKind::Link, 1, none, view(port_resources_725)},
    {std::string_view("ce8.from_cu3_tsm:dst", 20), 422, PortKind::Link, 2, none, view(port_resources_726)},
    {std::string_view("ce8.to_cu3_kvd:src", 18), 423, PortKind::Link, 1, none, view(port_resources_727)},
    {std::string_view("ce8.to_cu3_kvd:dst", 18), 423, PortKind::Link, 2, none, view(port_resources_728)},
    {std::string_view("ce8.from_cu3_kvd:src", 20), 424, PortKind::Link, 1, none, view(port_resources_729)},
    {std::string_view("ce8.from_cu3_kvd:dst", 20), 424, PortKind::Link, 2, none, view(port_resources_730)},
    {std::string_view("to_ce8:src", 10), 425, PortKind::Link, 1, none, view(port_resources_731)},
    {std::string_view("to_ce8:dst", 10), 425, PortKind::Link, 2, none, view(port_resources_732)},
    {std::string_view("from_ce8:src", 12), 426, PortKind::Link, 1, none, view(port_resources_733)},
    {std::string_view("from_ce8:dst", 12), 426, PortKind::Link, 2, none, view(port_resources_734)},
    {std::string_view("ce9.l2:data", 11), 427, PortKind::Storage, 3, 119, view(port_resources_735)},
    {std::string_view("ce9.cu0.cube:inputs", 19), 428, PortKind::Compute, 1, none, view(port_resources_736)},
    {std::string_view("ce9.cu0.cube:outputs", 20), 428, PortKind::Compute, 2, none, view(port_resources_737)},
    {std::string_view("ce9.cu0.simd:inputs", 19), 429, PortKind::Compute, 1, none, view(port_resources_738)},
    {std::string_view("ce9.cu0.simd:outputs", 20), 429, PortKind::Compute, 2, none, view(port_resources_739)},
    {std::string_view("ce9.cu0.sfu:inputs", 18), 430, PortKind::Compute, 1, none, view(port_resources_740)},
    {std::string_view("ce9.cu0.sfu:outputs", 19), 430, PortKind::Compute, 2, none, view(port_resources_741)},
    {std::string_view("ce9.cu0.shfl:inputs", 19), 431, PortKind::Compute, 1, none, view(port_resources_742)},
    {std::string_view("ce9.cu0.shfl:outputs", 20), 431, PortKind::Compute, 2, none, view(port_resources_743)},
    {std::string_view("ce9.cu0.tsm:data", 16), 432, PortKind::Storage, 3, 120, view(port_resources_744)},
    {std::string_view("ce9.cu0.kvd:data", 16), 433, PortKind::Storage, 3, 121, view(port_resources_745)},
    {std::string_view("ce9.cu0.register:data", 21), 434, PortKind::Storage, 3, 122, view(port_resources_746)},
    {std::string_view("ce9.to_cu0_tsm:src", 18), 435, PortKind::Link, 1, none, view(port_resources_747)},
    {std::string_view("ce9.to_cu0_tsm:dst", 18), 435, PortKind::Link, 2, none, view(port_resources_748)},
    {std::string_view("ce9.from_cu0_tsm:src", 20), 436, PortKind::Link, 1, none, view(port_resources_749)},
    {std::string_view("ce9.from_cu0_tsm:dst", 20), 436, PortKind::Link, 2, none, view(port_resources_750)},
    {std::string_view("ce9.to_cu0_kvd:src", 18), 437, PortKind::Link, 1, none, view(port_resources_751)},
    {std::string_view("ce9.to_cu0_kvd:dst", 18), 437, PortKind::Link, 2, none, view(port_resources_752)},
    {std::string_view("ce9.from_cu0_kvd:src", 20), 438, PortKind::Link, 1, none, view(port_resources_753)},
    {std::string_view("ce9.from_cu0_kvd:dst", 20), 438, PortKind::Link, 2, none, view(port_resources_754)},
    {std::string_view("ce9.cu1.cube:inputs", 19), 439, PortKind::Compute, 1, none, view(port_resources_755)},
    {std::string_view("ce9.cu1.cube:outputs", 20), 439, PortKind::Compute, 2, none, view(port_resources_756)},
    {std::string_view("ce9.cu1.simd:inputs", 19), 440, PortKind::Compute, 1, none, view(port_resources_757)},
    {std::string_view("ce9.cu1.simd:outputs", 20), 440, PortKind::Compute, 2, none, view(port_resources_758)},
    {std::string_view("ce9.cu1.sfu:inputs", 18), 441, PortKind::Compute, 1, none, view(port_resources_759)},
    {std::string_view("ce9.cu1.sfu:outputs", 19), 441, PortKind::Compute, 2, none, view(port_resources_760)},
    {std::string_view("ce9.cu1.shfl:inputs", 19), 442, PortKind::Compute, 1, none, view(port_resources_761)},
    {std::string_view("ce9.cu1.shfl:outputs", 20), 442, PortKind::Compute, 2, none, view(port_resources_762)},
    {std::string_view("ce9.cu1.tsm:data", 16), 443, PortKind::Storage, 3, 123, view(port_resources_763)},
    {std::string_view("ce9.cu1.kvd:data", 16), 444, PortKind::Storage, 3, 124, view(port_resources_764)},
    {std::string_view("ce9.cu1.register:data", 21), 445, PortKind::Storage, 3, 125, view(port_resources_765)},
    {std::string_view("ce9.to_cu1_tsm:src", 18), 446, PortKind::Link, 1, none, view(port_resources_766)},
    {std::string_view("ce9.to_cu1_tsm:dst", 18), 446, PortKind::Link, 2, none, view(port_resources_767)},
    {std::string_view("ce9.from_cu1_tsm:src", 20), 447, PortKind::Link, 1, none, view(port_resources_768)},
    {std::string_view("ce9.from_cu1_tsm:dst", 20), 447, PortKind::Link, 2, none, view(port_resources_769)},
    {std::string_view("ce9.to_cu1_kvd:src", 18), 448, PortKind::Link, 1, none, view(port_resources_770)},
    {std::string_view("ce9.to_cu1_kvd:dst", 18), 448, PortKind::Link, 2, none, view(port_resources_771)},
    {std::string_view("ce9.from_cu1_kvd:src", 20), 449, PortKind::Link, 1, none, view(port_resources_772)},
    {std::string_view("ce9.from_cu1_kvd:dst", 20), 449, PortKind::Link, 2, none, view(port_resources_773)},
    {std::string_view("ce9.cu2.cube:inputs", 19), 450, PortKind::Compute, 1, none, view(port_resources_774)},
    {std::string_view("ce9.cu2.cube:outputs", 20), 450, PortKind::Compute, 2, none, view(port_resources_775)},
    {std::string_view("ce9.cu2.simd:inputs", 19), 451, PortKind::Compute, 1, none, view(port_resources_776)},
    {std::string_view("ce9.cu2.simd:outputs", 20), 451, PortKind::Compute, 2, none, view(port_resources_777)},
    {std::string_view("ce9.cu2.sfu:inputs", 18), 452, PortKind::Compute, 1, none, view(port_resources_778)},
    {std::string_view("ce9.cu2.sfu:outputs", 19), 452, PortKind::Compute, 2, none, view(port_resources_779)},
    {std::string_view("ce9.cu2.shfl:inputs", 19), 453, PortKind::Compute, 1, none, view(port_resources_780)},
    {std::string_view("ce9.cu2.shfl:outputs", 20), 453, PortKind::Compute, 2, none, view(port_resources_781)},
    {std::string_view("ce9.cu2.tsm:data", 16), 454, PortKind::Storage, 3, 126, view(port_resources_782)},
    {std::string_view("ce9.cu2.kvd:data", 16), 455, PortKind::Storage, 3, 127, view(port_resources_783)},
    {std::string_view("ce9.cu2.register:data", 21), 456, PortKind::Storage, 3, 128, view(port_resources_784)},
    {std::string_view("ce9.to_cu2_tsm:src", 18), 457, PortKind::Link, 1, none, view(port_resources_785)},
    {std::string_view("ce9.to_cu2_tsm:dst", 18), 457, PortKind::Link, 2, none, view(port_resources_786)},
    {std::string_view("ce9.from_cu2_tsm:src", 20), 458, PortKind::Link, 1, none, view(port_resources_787)},
    {std::string_view("ce9.from_cu2_tsm:dst", 20), 458, PortKind::Link, 2, none, view(port_resources_788)},
    {std::string_view("ce9.to_cu2_kvd:src", 18), 459, PortKind::Link, 1, none, view(port_resources_789)},
    {std::string_view("ce9.to_cu2_kvd:dst", 18), 459, PortKind::Link, 2, none, view(port_resources_790)},
    {std::string_view("ce9.from_cu2_kvd:src", 20), 460, PortKind::Link, 1, none, view(port_resources_791)},
    {std::string_view("ce9.from_cu2_kvd:dst", 20), 460, PortKind::Link, 2, none, view(port_resources_792)},
    {std::string_view("to_ce9:src", 10), 461, PortKind::Link, 1, none, view(port_resources_793)},
    {std::string_view("to_ce9:dst", 10), 461, PortKind::Link, 2, none, view(port_resources_794)},
    {std::string_view("from_ce9:src", 12), 462, PortKind::Link, 1, none, view(port_resources_795)},
    {std::string_view("from_ce9:dst", 12), 462, PortKind::Link, 2, none, view(port_resources_796)},
}};
constexpr std::array<PortAlias, 127> aliases = {{
    {std::string_view("ce0.cu0:tsm", 11), 15},
    {std::string_view("ce0.cu0:kvd", 11), 16},
    {std::string_view("ce0.cu0:register", 16), 17},
    {std::string_view("ce0.cu1:tsm", 11), 34},
    {std::string_view("ce0.cu1:kvd", 11), 35},
    {std::string_view("ce0.cu1:register", 16), 36},
    {std::string_view("ce0.cu2:tsm", 11), 53},
    {std::string_view("ce0.cu2:kvd", 11), 54},
    {std::string_view("ce0.cu2:register", 16), 55},
    {std::string_view("ce0.cu3:tsm", 11), 72},
    {std::string_view("ce0.cu3:kvd", 11), 73},
    {std::string_view("ce0.cu3:register", 16), 74},
    {std::string_view("ce0:l2", 6), 6},
    {std::string_view("ce1.cu0:tsm", 11), 96},
    {std::string_view("ce1.cu0:kvd", 11), 97},
    {std::string_view("ce1.cu0:register", 16), 98},
    {std::string_view("ce1.cu1:tsm", 11), 115},
    {std::string_view("ce1.cu1:kvd", 11), 116},
    {std::string_view("ce1.cu1:register", 16), 117},
    {std::string_view("ce1.cu2:tsm", 11), 134},
    {std::string_view("ce1.cu2:kvd", 11), 135},
    {std::string_view("ce1.cu2:register", 16), 136},
    {std::string_view("ce1.cu3:tsm", 11), 153},
    {std::string_view("ce1.cu3:kvd", 11), 154},
    {std::string_view("ce1.cu3:register", 16), 155},
    {std::string_view("ce1:l2", 6), 87},
    {std::string_view("ce2.cu0:tsm", 11), 177},
    {std::string_view("ce2.cu0:kvd", 11), 178},
    {std::string_view("ce2.cu0:register", 16), 179},
    {std::string_view("ce2.cu1:tsm", 11), 196},
    {std::string_view("ce2.cu1:kvd", 11), 197},
    {std::string_view("ce2.cu1:register", 16), 198},
    {std::string_view("ce2.cu2:tsm", 11), 215},
    {std::string_view("ce2.cu2:kvd", 11), 216},
    {std::string_view("ce2.cu2:register", 16), 217},
    {std::string_view("ce2.cu3:tsm", 11), 234},
    {std::string_view("ce2.cu3:kvd", 11), 235},
    {std::string_view("ce2.cu3:register", 16), 236},
    {std::string_view("ce2:l2", 6), 168},
    {std::string_view("ce3.cu0:tsm", 11), 258},
    {std::string_view("ce3.cu0:kvd", 11), 259},
    {std::string_view("ce3.cu0:register", 16), 260},
    {std::string_view("ce3.cu1:tsm", 11), 277},
    {std::string_view("ce3.cu1:kvd", 11), 278},
    {std::string_view("ce3.cu1:register", 16), 279},
    {std::string_view("ce3.cu2:tsm", 11), 296},
    {std::string_view("ce3.cu2:kvd", 11), 297},
    {std::string_view("ce3.cu2:register", 16), 298},
    {std::string_view("ce3.cu3:tsm", 11), 315},
    {std::string_view("ce3.cu3:kvd", 11), 316},
    {std::string_view("ce3.cu3:register", 16), 317},
    {std::string_view("ce3:l2", 6), 249},
    {std::string_view("ce4.cu0:tsm", 11), 339},
    {std::string_view("ce4.cu0:kvd", 11), 340},
    {std::string_view("ce4.cu0:register", 16), 341},
    {std::string_view("ce4.cu1:tsm", 11), 358},
    {std::string_view("ce4.cu1:kvd", 11), 359},
    {std::string_view("ce4.cu1:register", 16), 360},
    {std::string_view("ce4.cu2:tsm", 11), 377},
    {std::string_view("ce4.cu2:kvd", 11), 378},
    {std::string_view("ce4.cu2:register", 16), 379},
    {std::string_view("ce4.cu3:tsm", 11), 396},
    {std::string_view("ce4.cu3:kvd", 11), 397},
    {std::string_view("ce4.cu3:register", 16), 398},
    {std::string_view("ce4:l2", 6), 330},
    {std::string_view("ce5.cu0:tsm", 11), 420},
    {std::string_view("ce5.cu0:kvd", 11), 421},
    {std::string_view("ce5.cu0:register", 16), 422},
    {std::string_view("ce5.cu1:tsm", 11), 439},
    {std::string_view("ce5.cu1:kvd", 11), 440},
    {std::string_view("ce5.cu1:register", 16), 441},
    {std::string_view("ce5.cu2:tsm", 11), 458},
    {std::string_view("ce5.cu2:kvd", 11), 459},
    {std::string_view("ce5.cu2:register", 16), 460},
    {std::string_view("ce5.cu3:tsm", 11), 477},
    {std::string_view("ce5.cu3:kvd", 11), 478},
    {std::string_view("ce5.cu3:register", 16), 479},
    {std::string_view("ce5:l2", 6), 411},
    {std::string_view("ce6.cu0:tsm", 11), 501},
    {std::string_view("ce6.cu0:kvd", 11), 502},
    {std::string_view("ce6.cu0:register", 16), 503},
    {std::string_view("ce6.cu1:tsm", 11), 520},
    {std::string_view("ce6.cu1:kvd", 11), 521},
    {std::string_view("ce6.cu1:register", 16), 522},
    {std::string_view("ce6.cu2:tsm", 11), 539},
    {std::string_view("ce6.cu2:kvd", 11), 540},
    {std::string_view("ce6.cu2:register", 16), 541},
    {std::string_view("ce6.cu3:tsm", 11), 558},
    {std::string_view("ce6.cu3:kvd", 11), 559},
    {std::string_view("ce6.cu3:register", 16), 560},
    {std::string_view("ce6:l2", 6), 492},
    {std::string_view("ce7.cu0:tsm", 11), 582},
    {std::string_view("ce7.cu0:kvd", 11), 583},
    {std::string_view("ce7.cu0:register", 16), 584},
    {std::string_view("ce7.cu1:tsm", 11), 601},
    {std::string_view("ce7.cu1:kvd", 11), 602},
    {std::string_view("ce7.cu1:register", 16), 603},
    {std::string_view("ce7.cu2:tsm", 11), 620},
    {std::string_view("ce7.cu2:kvd", 11), 621},
    {std::string_view("ce7.cu2:register", 16), 622},
    {std::string_view("ce7.cu3:tsm", 11), 639},
    {std::string_view("ce7.cu3:kvd", 11), 640},
    {std::string_view("ce7.cu3:register", 16), 641},
    {std::string_view("ce7:l2", 6), 573},
    {std::string_view("ce8.cu0:tsm", 11), 663},
    {std::string_view("ce8.cu0:kvd", 11), 664},
    {std::string_view("ce8.cu0:register", 16), 665},
    {std::string_view("ce8.cu1:tsm", 11), 682},
    {std::string_view("ce8.cu1:kvd", 11), 683},
    {std::string_view("ce8.cu1:register", 16), 684},
    {std::string_view("ce8.cu2:tsm", 11), 701},
    {std::string_view("ce8.cu2:kvd", 11), 702},
    {std::string_view("ce8.cu2:register", 16), 703},
    {std::string_view("ce8.cu3:tsm", 11), 720},
    {std::string_view("ce8.cu3:kvd", 11), 721},
    {std::string_view("ce8.cu3:register", 16), 722},
    {std::string_view("ce8:l2", 6), 654},
    {std::string_view("ce9.cu0:tsm", 11), 744},
    {std::string_view("ce9.cu0:kvd", 11), 745},
    {std::string_view("ce9.cu0:register", 16), 746},
    {std::string_view("ce9.cu1:tsm", 11), 763},
    {std::string_view("ce9.cu1:kvd", 11), 764},
    {std::string_view("ce9.cu1:register", 16), 765},
    {std::string_view("ce9.cu2:tsm", 11), 782},
    {std::string_view("ce9.cu2:kvd", 11), 783},
    {std::string_view("ce9.cu2:register", 16), 784},
    {std::string_view("ce9:l2", 6), 735},
}};
constexpr std::array<ComputeAccess, 390> compute_access = {{
    {7, 3},
    {7, 5},
    {8, 3},
    {8, 5},
    {9, 5},
    {10, 5},
    {11, 5},
    {12, 5},
    {13, 5},
    {14, 5},
    {26, 6},
    {26, 8},
    {27, 6},
    {27, 8},
    {28, 8},
    {29, 8},
    {30, 8},
    {31, 8},
    {32, 8},
    {33, 8},
    {45, 9},
    {45, 11},
    {46, 9},
    {46, 11},
    {47, 11},
    {48, 11},
    {49, 11},
    {50, 11},
    {51, 11},
    {52, 11},
    {64, 12},
    {64, 14},
    {65, 12},
    {65, 14},
    {66, 14},
    {67, 14},
    {68, 14},
    {69, 14},
    {70, 14},
    {71, 14},
    {88, 16},
    {88, 18},
    {89, 16},
    {89, 18},
    {90, 18},
    {91, 18},
    {92, 18},
    {93, 18},
    {94, 18},
    {95, 18},
    {107, 19},
    {107, 21},
    {108, 19},
    {108, 21},
    {109, 21},
    {110, 21},
    {111, 21},
    {112, 21},
    {113, 21},
    {114, 21},
    {126, 22},
    {126, 24},
    {127, 22},
    {127, 24},
    {128, 24},
    {129, 24},
    {130, 24},
    {131, 24},
    {132, 24},
    {133, 24},
    {145, 25},
    {145, 27},
    {146, 25},
    {146, 27},
    {147, 27},
    {148, 27},
    {149, 27},
    {150, 27},
    {151, 27},
    {152, 27},
    {169, 29},
    {169, 31},
    {170, 29},
    {170, 31},
    {171, 31},
    {172, 31},
    {173, 31},
    {174, 31},
    {175, 31},
    {176, 31},
    {188, 32},
    {188, 34},
    {189, 32},
    {189, 34},
    {190, 34},
    {191, 34},
    {192, 34},
    {193, 34},
    {194, 34},
    {195, 34},
    {207, 35},
    {207, 37},
    {208, 35},
    {208, 37},
    {209, 37},
    {210, 37},
    {211, 37},
    {212, 37},
    {213, 37},
    {214, 37},
    {226, 38},
    {226, 40},
    {227, 38},
    {227, 40},
    {228, 40},
    {229, 40},
    {230, 40},
    {231, 40},
    {232, 40},
    {233, 40},
    {250, 42},
    {250, 44},
    {251, 42},
    {251, 44},
    {252, 44},
    {253, 44},
    {254, 44},
    {255, 44},
    {256, 44},
    {257, 44},
    {269, 45},
    {269, 47},
    {270, 45},
    {270, 47},
    {271, 47},
    {272, 47},
    {273, 47},
    {274, 47},
    {275, 47},
    {276, 47},
    {288, 48},
    {288, 50},
    {289, 48},
    {289, 50},
    {290, 50},
    {291, 50},
    {292, 50},
    {293, 50},
    {294, 50},
    {295, 50},
    {307, 51},
    {307, 53},
    {308, 51},
    {308, 53},
    {309, 53},
    {310, 53},
    {311, 53},
    {312, 53},
    {313, 53},
    {314, 53},
    {331, 55},
    {331, 57},
    {332, 55},
    {332, 57},
    {333, 57},
    {334, 57},
    {335, 57},
    {336, 57},
    {337, 57},
    {338, 57},
    {350, 58},
    {350, 60},
    {351, 58},
    {351, 60},
    {352, 60},
    {353, 60},
    {354, 60},
    {355, 60},
    {356, 60},
    {357, 60},
    {369, 61},
    {369, 63},
    {370, 61},
    {370, 63},
    {371, 63},
    {372, 63},
    {373, 63},
    {374, 63},
    {375, 63},
    {376, 63},
    {388, 64},
    {388, 66},
    {389, 64},
    {389, 66},
    {390, 66},
    {391, 66},
    {392, 66},
    {393, 66},
    {394, 66},
    {395, 66},
    {412, 68},
    {412, 70},
    {413, 68},
    {413, 70},
    {414, 70},
    {415, 70},
    {416, 70},
    {417, 70},
    {418, 70},
    {419, 70},
    {431, 71},
    {431, 73},
    {432, 71},
    {432, 73},
    {433, 73},
    {434, 73},
    {435, 73},
    {436, 73},
    {437, 73},
    {438, 73},
    {450, 74},
    {450, 76},
    {451, 74},
    {451, 76},
    {452, 76},
    {453, 76},
    {454, 76},
    {455, 76},
    {456, 76},
    {457, 76},
    {469, 77},
    {469, 79},
    {470, 77},
    {470, 79},
    {471, 79},
    {472, 79},
    {473, 79},
    {474, 79},
    {475, 79},
    {476, 79},
    {493, 81},
    {493, 83},
    {494, 81},
    {494, 83},
    {495, 83},
    {496, 83},
    {497, 83},
    {498, 83},
    {499, 83},
    {500, 83},
    {512, 84},
    {512, 86},
    {513, 84},
    {513, 86},
    {514, 86},
    {515, 86},
    {516, 86},
    {517, 86},
    {518, 86},
    {519, 86},
    {531, 87},
    {531, 89},
    {532, 87},
    {532, 89},
    {533, 89},
    {534, 89},
    {535, 89},
    {536, 89},
    {537, 89},
    {538, 89},
    {550, 90},
    {550, 92},
    {551, 90},
    {551, 92},
    {552, 92},
    {553, 92},
    {554, 92},
    {555, 92},
    {556, 92},
    {557, 92},
    {574, 94},
    {574, 96},
    {575, 94},
    {575, 96},
    {576, 96},
    {577, 96},
    {578, 96},
    {579, 96},
    {580, 96},
    {581, 96},
    {593, 97},
    {593, 99},
    {594, 97},
    {594, 99},
    {595, 99},
    {596, 99},
    {597, 99},
    {598, 99},
    {599, 99},
    {600, 99},
    {612, 100},
    {612, 102},
    {613, 100},
    {613, 102},
    {614, 102},
    {615, 102},
    {616, 102},
    {617, 102},
    {618, 102},
    {619, 102},
    {631, 103},
    {631, 105},
    {632, 103},
    {632, 105},
    {633, 105},
    {634, 105},
    {635, 105},
    {636, 105},
    {637, 105},
    {638, 105},
    {655, 107},
    {655, 109},
    {656, 107},
    {656, 109},
    {657, 109},
    {658, 109},
    {659, 109},
    {660, 109},
    {661, 109},
    {662, 109},
    {674, 110},
    {674, 112},
    {675, 110},
    {675, 112},
    {676, 112},
    {677, 112},
    {678, 112},
    {679, 112},
    {680, 112},
    {681, 112},
    {693, 113},
    {693, 115},
    {694, 113},
    {694, 115},
    {695, 115},
    {696, 115},
    {697, 115},
    {698, 115},
    {699, 115},
    {700, 115},
    {712, 116},
    {712, 118},
    {713, 116},
    {713, 118},
    {714, 118},
    {715, 118},
    {716, 118},
    {717, 118},
    {718, 118},
    {719, 118},
    {736, 120},
    {736, 122},
    {737, 120},
    {737, 122},
    {738, 122},
    {739, 122},
    {740, 122},
    {741, 122},
    {742, 122},
    {743, 122},
    {755, 123},
    {755, 125},
    {756, 123},
    {756, 125},
    {757, 125},
    {758, 125},
    {759, 125},
    {760, 125},
    {761, 125},
    {762, 125},
    {774, 126},
    {774, 128},
    {775, 126},
    {775, 128},
    {776, 128},
    {777, 128},
    {778, 128},
    {779, 128},
    {780, 128},
    {781, 128},
}};
constexpr std::array<std::uint32_t, 20> pool_links_0 = {{
    18,
    19,
    36,
    37,
    54,
    55,
    72,
    73,
    90,
    91,
    108,
    109,
    126,
    127,
    144,
    145,
    162,
    163,
    176,
    177,
}};
constexpr std::array<SharedBandwidth, 1> shared_bandwidth = {{
    {std::string_view("llc_fabric", 10), {2662400000000.0, 2662400000000.0, true, 2662400000000.0}, view(pool_links_0)},
}};
constexpr std::array<Member, 21> group_members_0 = {{
    {MemberKind::Component, 4},
    {MemberKind::Group, 1},
    {MemberKind::Component, 12},
    {MemberKind::Component, 13},
    {MemberKind::Component, 14},
    {MemberKind::Component, 15},
    {MemberKind::Group, 2},
    {MemberKind::Component, 23},
    {MemberKind::Component, 24},
    {MemberKind::Component, 25},
    {MemberKind::Component, 26},
    {MemberKind::Group, 3},
    {MemberKind::Component, 34},
    {MemberKind::Component, 35},
    {MemberKind::Component, 36},
    {MemberKind::Component, 37},
    {MemberKind::Group, 4},
    {MemberKind::Component, 45},
    {MemberKind::Component, 46},
    {MemberKind::Component, 47},
    {MemberKind::Component, 48},
}};
constexpr std::array<Member, 7> group_members_1 = {{
    {MemberKind::Component, 5},
    {MemberKind::Component, 6},
    {MemberKind::Component, 7},
    {MemberKind::Component, 8},
    {MemberKind::Component, 9},
    {MemberKind::Component, 10},
    {MemberKind::Component, 11},
}};
constexpr std::array<Member, 7> group_members_2 = {{
    {MemberKind::Component, 16},
    {MemberKind::Component, 17},
    {MemberKind::Component, 18},
    {MemberKind::Component, 19},
    {MemberKind::Component, 20},
    {MemberKind::Component, 21},
    {MemberKind::Component, 22},
}};
constexpr std::array<Member, 7> group_members_3 = {{
    {MemberKind::Component, 27},
    {MemberKind::Component, 28},
    {MemberKind::Component, 29},
    {MemberKind::Component, 30},
    {MemberKind::Component, 31},
    {MemberKind::Component, 32},
    {MemberKind::Component, 33},
}};
constexpr std::array<Member, 7> group_members_4 = {{
    {MemberKind::Component, 38},
    {MemberKind::Component, 39},
    {MemberKind::Component, 40},
    {MemberKind::Component, 41},
    {MemberKind::Component, 42},
    {MemberKind::Component, 43},
    {MemberKind::Component, 44},
}};
constexpr std::array<Member, 21> group_members_5 = {{
    {MemberKind::Component, 51},
    {MemberKind::Group, 6},
    {MemberKind::Component, 59},
    {MemberKind::Component, 60},
    {MemberKind::Component, 61},
    {MemberKind::Component, 62},
    {MemberKind::Group, 7},
    {MemberKind::Component, 70},
    {MemberKind::Component, 71},
    {MemberKind::Component, 72},
    {MemberKind::Component, 73},
    {MemberKind::Group, 8},
    {MemberKind::Component, 81},
    {MemberKind::Component, 82},
    {MemberKind::Component, 83},
    {MemberKind::Component, 84},
    {MemberKind::Group, 9},
    {MemberKind::Component, 92},
    {MemberKind::Component, 93},
    {MemberKind::Component, 94},
    {MemberKind::Component, 95},
}};
constexpr std::array<Member, 7> group_members_6 = {{
    {MemberKind::Component, 52},
    {MemberKind::Component, 53},
    {MemberKind::Component, 54},
    {MemberKind::Component, 55},
    {MemberKind::Component, 56},
    {MemberKind::Component, 57},
    {MemberKind::Component, 58},
}};
constexpr std::array<Member, 7> group_members_7 = {{
    {MemberKind::Component, 63},
    {MemberKind::Component, 64},
    {MemberKind::Component, 65},
    {MemberKind::Component, 66},
    {MemberKind::Component, 67},
    {MemberKind::Component, 68},
    {MemberKind::Component, 69},
}};
constexpr std::array<Member, 7> group_members_8 = {{
    {MemberKind::Component, 74},
    {MemberKind::Component, 75},
    {MemberKind::Component, 76},
    {MemberKind::Component, 77},
    {MemberKind::Component, 78},
    {MemberKind::Component, 79},
    {MemberKind::Component, 80},
}};
constexpr std::array<Member, 7> group_members_9 = {{
    {MemberKind::Component, 85},
    {MemberKind::Component, 86},
    {MemberKind::Component, 87},
    {MemberKind::Component, 88},
    {MemberKind::Component, 89},
    {MemberKind::Component, 90},
    {MemberKind::Component, 91},
}};
constexpr std::array<Member, 21> group_members_10 = {{
    {MemberKind::Component, 98},
    {MemberKind::Group, 11},
    {MemberKind::Component, 106},
    {MemberKind::Component, 107},
    {MemberKind::Component, 108},
    {MemberKind::Component, 109},
    {MemberKind::Group, 12},
    {MemberKind::Component, 117},
    {MemberKind::Component, 118},
    {MemberKind::Component, 119},
    {MemberKind::Component, 120},
    {MemberKind::Group, 13},
    {MemberKind::Component, 128},
    {MemberKind::Component, 129},
    {MemberKind::Component, 130},
    {MemberKind::Component, 131},
    {MemberKind::Group, 14},
    {MemberKind::Component, 139},
    {MemberKind::Component, 140},
    {MemberKind::Component, 141},
    {MemberKind::Component, 142},
}};
constexpr std::array<Member, 7> group_members_11 = {{
    {MemberKind::Component, 99},
    {MemberKind::Component, 100},
    {MemberKind::Component, 101},
    {MemberKind::Component, 102},
    {MemberKind::Component, 103},
    {MemberKind::Component, 104},
    {MemberKind::Component, 105},
}};
constexpr std::array<Member, 7> group_members_12 = {{
    {MemberKind::Component, 110},
    {MemberKind::Component, 111},
    {MemberKind::Component, 112},
    {MemberKind::Component, 113},
    {MemberKind::Component, 114},
    {MemberKind::Component, 115},
    {MemberKind::Component, 116},
}};
constexpr std::array<Member, 7> group_members_13 = {{
    {MemberKind::Component, 121},
    {MemberKind::Component, 122},
    {MemberKind::Component, 123},
    {MemberKind::Component, 124},
    {MemberKind::Component, 125},
    {MemberKind::Component, 126},
    {MemberKind::Component, 127},
}};
constexpr std::array<Member, 7> group_members_14 = {{
    {MemberKind::Component, 132},
    {MemberKind::Component, 133},
    {MemberKind::Component, 134},
    {MemberKind::Component, 135},
    {MemberKind::Component, 136},
    {MemberKind::Component, 137},
    {MemberKind::Component, 138},
}};
constexpr std::array<Member, 21> group_members_15 = {{
    {MemberKind::Component, 145},
    {MemberKind::Group, 16},
    {MemberKind::Component, 153},
    {MemberKind::Component, 154},
    {MemberKind::Component, 155},
    {MemberKind::Component, 156},
    {MemberKind::Group, 17},
    {MemberKind::Component, 164},
    {MemberKind::Component, 165},
    {MemberKind::Component, 166},
    {MemberKind::Component, 167},
    {MemberKind::Group, 18},
    {MemberKind::Component, 175},
    {MemberKind::Component, 176},
    {MemberKind::Component, 177},
    {MemberKind::Component, 178},
    {MemberKind::Group, 19},
    {MemberKind::Component, 186},
    {MemberKind::Component, 187},
    {MemberKind::Component, 188},
    {MemberKind::Component, 189},
}};
constexpr std::array<Member, 7> group_members_16 = {{
    {MemberKind::Component, 146},
    {MemberKind::Component, 147},
    {MemberKind::Component, 148},
    {MemberKind::Component, 149},
    {MemberKind::Component, 150},
    {MemberKind::Component, 151},
    {MemberKind::Component, 152},
}};
constexpr std::array<Member, 7> group_members_17 = {{
    {MemberKind::Component, 157},
    {MemberKind::Component, 158},
    {MemberKind::Component, 159},
    {MemberKind::Component, 160},
    {MemberKind::Component, 161},
    {MemberKind::Component, 162},
    {MemberKind::Component, 163},
}};
constexpr std::array<Member, 7> group_members_18 = {{
    {MemberKind::Component, 168},
    {MemberKind::Component, 169},
    {MemberKind::Component, 170},
    {MemberKind::Component, 171},
    {MemberKind::Component, 172},
    {MemberKind::Component, 173},
    {MemberKind::Component, 174},
}};
constexpr std::array<Member, 7> group_members_19 = {{
    {MemberKind::Component, 179},
    {MemberKind::Component, 180},
    {MemberKind::Component, 181},
    {MemberKind::Component, 182},
    {MemberKind::Component, 183},
    {MemberKind::Component, 184},
    {MemberKind::Component, 185},
}};
constexpr std::array<Member, 21> group_members_20 = {{
    {MemberKind::Component, 192},
    {MemberKind::Group, 21},
    {MemberKind::Component, 200},
    {MemberKind::Component, 201},
    {MemberKind::Component, 202},
    {MemberKind::Component, 203},
    {MemberKind::Group, 22},
    {MemberKind::Component, 211},
    {MemberKind::Component, 212},
    {MemberKind::Component, 213},
    {MemberKind::Component, 214},
    {MemberKind::Group, 23},
    {MemberKind::Component, 222},
    {MemberKind::Component, 223},
    {MemberKind::Component, 224},
    {MemberKind::Component, 225},
    {MemberKind::Group, 24},
    {MemberKind::Component, 233},
    {MemberKind::Component, 234},
    {MemberKind::Component, 235},
    {MemberKind::Component, 236},
}};
constexpr std::array<Member, 7> group_members_21 = {{
    {MemberKind::Component, 193},
    {MemberKind::Component, 194},
    {MemberKind::Component, 195},
    {MemberKind::Component, 196},
    {MemberKind::Component, 197},
    {MemberKind::Component, 198},
    {MemberKind::Component, 199},
}};
constexpr std::array<Member, 7> group_members_22 = {{
    {MemberKind::Component, 204},
    {MemberKind::Component, 205},
    {MemberKind::Component, 206},
    {MemberKind::Component, 207},
    {MemberKind::Component, 208},
    {MemberKind::Component, 209},
    {MemberKind::Component, 210},
}};
constexpr std::array<Member, 7> group_members_23 = {{
    {MemberKind::Component, 215},
    {MemberKind::Component, 216},
    {MemberKind::Component, 217},
    {MemberKind::Component, 218},
    {MemberKind::Component, 219},
    {MemberKind::Component, 220},
    {MemberKind::Component, 221},
}};
constexpr std::array<Member, 7> group_members_24 = {{
    {MemberKind::Component, 226},
    {MemberKind::Component, 227},
    {MemberKind::Component, 228},
    {MemberKind::Component, 229},
    {MemberKind::Component, 230},
    {MemberKind::Component, 231},
    {MemberKind::Component, 232},
}};
constexpr std::array<Member, 21> group_members_25 = {{
    {MemberKind::Component, 239},
    {MemberKind::Group, 26},
    {MemberKind::Component, 247},
    {MemberKind::Component, 248},
    {MemberKind::Component, 249},
    {MemberKind::Component, 250},
    {MemberKind::Group, 27},
    {MemberKind::Component, 258},
    {MemberKind::Component, 259},
    {MemberKind::Component, 260},
    {MemberKind::Component, 261},
    {MemberKind::Group, 28},
    {MemberKind::Component, 269},
    {MemberKind::Component, 270},
    {MemberKind::Component, 271},
    {MemberKind::Component, 272},
    {MemberKind::Group, 29},
    {MemberKind::Component, 280},
    {MemberKind::Component, 281},
    {MemberKind::Component, 282},
    {MemberKind::Component, 283},
}};
constexpr std::array<Member, 7> group_members_26 = {{
    {MemberKind::Component, 240},
    {MemberKind::Component, 241},
    {MemberKind::Component, 242},
    {MemberKind::Component, 243},
    {MemberKind::Component, 244},
    {MemberKind::Component, 245},
    {MemberKind::Component, 246},
}};
constexpr std::array<Member, 7> group_members_27 = {{
    {MemberKind::Component, 251},
    {MemberKind::Component, 252},
    {MemberKind::Component, 253},
    {MemberKind::Component, 254},
    {MemberKind::Component, 255},
    {MemberKind::Component, 256},
    {MemberKind::Component, 257},
}};
constexpr std::array<Member, 7> group_members_28 = {{
    {MemberKind::Component, 262},
    {MemberKind::Component, 263},
    {MemberKind::Component, 264},
    {MemberKind::Component, 265},
    {MemberKind::Component, 266},
    {MemberKind::Component, 267},
    {MemberKind::Component, 268},
}};
constexpr std::array<Member, 7> group_members_29 = {{
    {MemberKind::Component, 273},
    {MemberKind::Component, 274},
    {MemberKind::Component, 275},
    {MemberKind::Component, 276},
    {MemberKind::Component, 277},
    {MemberKind::Component, 278},
    {MemberKind::Component, 279},
}};
constexpr std::array<Member, 21> group_members_30 = {{
    {MemberKind::Component, 286},
    {MemberKind::Group, 31},
    {MemberKind::Component, 294},
    {MemberKind::Component, 295},
    {MemberKind::Component, 296},
    {MemberKind::Component, 297},
    {MemberKind::Group, 32},
    {MemberKind::Component, 305},
    {MemberKind::Component, 306},
    {MemberKind::Component, 307},
    {MemberKind::Component, 308},
    {MemberKind::Group, 33},
    {MemberKind::Component, 316},
    {MemberKind::Component, 317},
    {MemberKind::Component, 318},
    {MemberKind::Component, 319},
    {MemberKind::Group, 34},
    {MemberKind::Component, 327},
    {MemberKind::Component, 328},
    {MemberKind::Component, 329},
    {MemberKind::Component, 330},
}};
constexpr std::array<Member, 7> group_members_31 = {{
    {MemberKind::Component, 287},
    {MemberKind::Component, 288},
    {MemberKind::Component, 289},
    {MemberKind::Component, 290},
    {MemberKind::Component, 291},
    {MemberKind::Component, 292},
    {MemberKind::Component, 293},
}};
constexpr std::array<Member, 7> group_members_32 = {{
    {MemberKind::Component, 298},
    {MemberKind::Component, 299},
    {MemberKind::Component, 300},
    {MemberKind::Component, 301},
    {MemberKind::Component, 302},
    {MemberKind::Component, 303},
    {MemberKind::Component, 304},
}};
constexpr std::array<Member, 7> group_members_33 = {{
    {MemberKind::Component, 309},
    {MemberKind::Component, 310},
    {MemberKind::Component, 311},
    {MemberKind::Component, 312},
    {MemberKind::Component, 313},
    {MemberKind::Component, 314},
    {MemberKind::Component, 315},
}};
constexpr std::array<Member, 7> group_members_34 = {{
    {MemberKind::Component, 320},
    {MemberKind::Component, 321},
    {MemberKind::Component, 322},
    {MemberKind::Component, 323},
    {MemberKind::Component, 324},
    {MemberKind::Component, 325},
    {MemberKind::Component, 326},
}};
constexpr std::array<Member, 21> group_members_35 = {{
    {MemberKind::Component, 333},
    {MemberKind::Group, 36},
    {MemberKind::Component, 341},
    {MemberKind::Component, 342},
    {MemberKind::Component, 343},
    {MemberKind::Component, 344},
    {MemberKind::Group, 37},
    {MemberKind::Component, 352},
    {MemberKind::Component, 353},
    {MemberKind::Component, 354},
    {MemberKind::Component, 355},
    {MemberKind::Group, 38},
    {MemberKind::Component, 363},
    {MemberKind::Component, 364},
    {MemberKind::Component, 365},
    {MemberKind::Component, 366},
    {MemberKind::Group, 39},
    {MemberKind::Component, 374},
    {MemberKind::Component, 375},
    {MemberKind::Component, 376},
    {MemberKind::Component, 377},
}};
constexpr std::array<Member, 7> group_members_36 = {{
    {MemberKind::Component, 334},
    {MemberKind::Component, 335},
    {MemberKind::Component, 336},
    {MemberKind::Component, 337},
    {MemberKind::Component, 338},
    {MemberKind::Component, 339},
    {MemberKind::Component, 340},
}};
constexpr std::array<Member, 7> group_members_37 = {{
    {MemberKind::Component, 345},
    {MemberKind::Component, 346},
    {MemberKind::Component, 347},
    {MemberKind::Component, 348},
    {MemberKind::Component, 349},
    {MemberKind::Component, 350},
    {MemberKind::Component, 351},
}};
constexpr std::array<Member, 7> group_members_38 = {{
    {MemberKind::Component, 356},
    {MemberKind::Component, 357},
    {MemberKind::Component, 358},
    {MemberKind::Component, 359},
    {MemberKind::Component, 360},
    {MemberKind::Component, 361},
    {MemberKind::Component, 362},
}};
constexpr std::array<Member, 7> group_members_39 = {{
    {MemberKind::Component, 367},
    {MemberKind::Component, 368},
    {MemberKind::Component, 369},
    {MemberKind::Component, 370},
    {MemberKind::Component, 371},
    {MemberKind::Component, 372},
    {MemberKind::Component, 373},
}};
constexpr std::array<Member, 21> group_members_40 = {{
    {MemberKind::Component, 380},
    {MemberKind::Group, 41},
    {MemberKind::Component, 388},
    {MemberKind::Component, 389},
    {MemberKind::Component, 390},
    {MemberKind::Component, 391},
    {MemberKind::Group, 42},
    {MemberKind::Component, 399},
    {MemberKind::Component, 400},
    {MemberKind::Component, 401},
    {MemberKind::Component, 402},
    {MemberKind::Group, 43},
    {MemberKind::Component, 410},
    {MemberKind::Component, 411},
    {MemberKind::Component, 412},
    {MemberKind::Component, 413},
    {MemberKind::Group, 44},
    {MemberKind::Component, 421},
    {MemberKind::Component, 422},
    {MemberKind::Component, 423},
    {MemberKind::Component, 424},
}};
constexpr std::array<Member, 7> group_members_41 = {{
    {MemberKind::Component, 381},
    {MemberKind::Component, 382},
    {MemberKind::Component, 383},
    {MemberKind::Component, 384},
    {MemberKind::Component, 385},
    {MemberKind::Component, 386},
    {MemberKind::Component, 387},
}};
constexpr std::array<Member, 7> group_members_42 = {{
    {MemberKind::Component, 392},
    {MemberKind::Component, 393},
    {MemberKind::Component, 394},
    {MemberKind::Component, 395},
    {MemberKind::Component, 396},
    {MemberKind::Component, 397},
    {MemberKind::Component, 398},
}};
constexpr std::array<Member, 7> group_members_43 = {{
    {MemberKind::Component, 403},
    {MemberKind::Component, 404},
    {MemberKind::Component, 405},
    {MemberKind::Component, 406},
    {MemberKind::Component, 407},
    {MemberKind::Component, 408},
    {MemberKind::Component, 409},
}};
constexpr std::array<Member, 7> group_members_44 = {{
    {MemberKind::Component, 414},
    {MemberKind::Component, 415},
    {MemberKind::Component, 416},
    {MemberKind::Component, 417},
    {MemberKind::Component, 418},
    {MemberKind::Component, 419},
    {MemberKind::Component, 420},
}};
constexpr std::array<Member, 16> group_members_45 = {{
    {MemberKind::Component, 427},
    {MemberKind::Group, 46},
    {MemberKind::Component, 435},
    {MemberKind::Component, 436},
    {MemberKind::Component, 437},
    {MemberKind::Component, 438},
    {MemberKind::Group, 47},
    {MemberKind::Component, 446},
    {MemberKind::Component, 447},
    {MemberKind::Component, 448},
    {MemberKind::Component, 449},
    {MemberKind::Group, 48},
    {MemberKind::Component, 457},
    {MemberKind::Component, 458},
    {MemberKind::Component, 459},
    {MemberKind::Component, 460},
}};
constexpr std::array<Member, 7> group_members_46 = {{
    {MemberKind::Component, 428},
    {MemberKind::Component, 429},
    {MemberKind::Component, 430},
    {MemberKind::Component, 431},
    {MemberKind::Component, 432},
    {MemberKind::Component, 433},
    {MemberKind::Component, 434},
}};
constexpr std::array<Member, 7> group_members_47 = {{
    {MemberKind::Component, 439},
    {MemberKind::Component, 440},
    {MemberKind::Component, 441},
    {MemberKind::Component, 442},
    {MemberKind::Component, 443},
    {MemberKind::Component, 444},
    {MemberKind::Component, 445},
}};
constexpr std::array<Member, 7> group_members_48 = {{
    {MemberKind::Component, 450},
    {MemberKind::Component, 451},
    {MemberKind::Component, 452},
    {MemberKind::Component, 453},
    {MemberKind::Component, 454},
    {MemberKind::Component, 455},
    {MemberKind::Component, 456},
}};
constexpr std::array<Group, 49> groups = {{
    {std::string_view("ce0", 3), std::string_view("CE", 2), none, view(group_members_0)},
    {std::string_view("ce0.cu0", 7), std::string_view("CU", 2), 0, view(group_members_1)},
    {std::string_view("ce0.cu1", 7), std::string_view("CU", 2), 0, view(group_members_2)},
    {std::string_view("ce0.cu2", 7), std::string_view("CU", 2), 0, view(group_members_3)},
    {std::string_view("ce0.cu3", 7), std::string_view("CU", 2), 0, view(group_members_4)},
    {std::string_view("ce1", 3), std::string_view("CE", 2), none, view(group_members_5)},
    {std::string_view("ce1.cu0", 7), std::string_view("CU", 2), 5, view(group_members_6)},
    {std::string_view("ce1.cu1", 7), std::string_view("CU", 2), 5, view(group_members_7)},
    {std::string_view("ce1.cu2", 7), std::string_view("CU", 2), 5, view(group_members_8)},
    {std::string_view("ce1.cu3", 7), std::string_view("CU", 2), 5, view(group_members_9)},
    {std::string_view("ce2", 3), std::string_view("CE", 2), none, view(group_members_10)},
    {std::string_view("ce2.cu0", 7), std::string_view("CU", 2), 10, view(group_members_11)},
    {std::string_view("ce2.cu1", 7), std::string_view("CU", 2), 10, view(group_members_12)},
    {std::string_view("ce2.cu2", 7), std::string_view("CU", 2), 10, view(group_members_13)},
    {std::string_view("ce2.cu3", 7), std::string_view("CU", 2), 10, view(group_members_14)},
    {std::string_view("ce3", 3), std::string_view("CE", 2), none, view(group_members_15)},
    {std::string_view("ce3.cu0", 7), std::string_view("CU", 2), 15, view(group_members_16)},
    {std::string_view("ce3.cu1", 7), std::string_view("CU", 2), 15, view(group_members_17)},
    {std::string_view("ce3.cu2", 7), std::string_view("CU", 2), 15, view(group_members_18)},
    {std::string_view("ce3.cu3", 7), std::string_view("CU", 2), 15, view(group_members_19)},
    {std::string_view("ce4", 3), std::string_view("CE", 2), none, view(group_members_20)},
    {std::string_view("ce4.cu0", 7), std::string_view("CU", 2), 20, view(group_members_21)},
    {std::string_view("ce4.cu1", 7), std::string_view("CU", 2), 20, view(group_members_22)},
    {std::string_view("ce4.cu2", 7), std::string_view("CU", 2), 20, view(group_members_23)},
    {std::string_view("ce4.cu3", 7), std::string_view("CU", 2), 20, view(group_members_24)},
    {std::string_view("ce5", 3), std::string_view("CE", 2), none, view(group_members_25)},
    {std::string_view("ce5.cu0", 7), std::string_view("CU", 2), 25, view(group_members_26)},
    {std::string_view("ce5.cu1", 7), std::string_view("CU", 2), 25, view(group_members_27)},
    {std::string_view("ce5.cu2", 7), std::string_view("CU", 2), 25, view(group_members_28)},
    {std::string_view("ce5.cu3", 7), std::string_view("CU", 2), 25, view(group_members_29)},
    {std::string_view("ce6", 3), std::string_view("CE", 2), none, view(group_members_30)},
    {std::string_view("ce6.cu0", 7), std::string_view("CU", 2), 30, view(group_members_31)},
    {std::string_view("ce6.cu1", 7), std::string_view("CU", 2), 30, view(group_members_32)},
    {std::string_view("ce6.cu2", 7), std::string_view("CU", 2), 30, view(group_members_33)},
    {std::string_view("ce6.cu3", 7), std::string_view("CU", 2), 30, view(group_members_34)},
    {std::string_view("ce7", 3), std::string_view("CE", 2), none, view(group_members_35)},
    {std::string_view("ce7.cu0", 7), std::string_view("CU", 2), 35, view(group_members_36)},
    {std::string_view("ce7.cu1", 7), std::string_view("CU", 2), 35, view(group_members_37)},
    {std::string_view("ce7.cu2", 7), std::string_view("CU", 2), 35, view(group_members_38)},
    {std::string_view("ce7.cu3", 7), std::string_view("CU", 2), 35, view(group_members_39)},
    {std::string_view("ce8", 3), std::string_view("CE", 2), none, view(group_members_40)},
    {std::string_view("ce8.cu0", 7), std::string_view("CU", 2), 40, view(group_members_41)},
    {std::string_view("ce8.cu1", 7), std::string_view("CU", 2), 40, view(group_members_42)},
    {std::string_view("ce8.cu2", 7), std::string_view("CU", 2), 40, view(group_members_43)},
    {std::string_view("ce8.cu3", 7), std::string_view("CU", 2), 40, view(group_members_44)},
    {std::string_view("ce9", 3), std::string_view("CE", 2), none, view(group_members_45)},
    {std::string_view("ce9.cu0", 7), std::string_view("CU", 2), 45, view(group_members_46)},
    {std::string_view("ce9.cu1", 7), std::string_view("CU", 2), 45, view(group_members_47)},
    {std::string_view("ce9.cu2", 7), std::string_view("CU", 2), 45, view(group_members_48)},
}};
constexpr Architecture instance = {2, std::string_view("ppu15", 5), view(components), view(computes), view(storages), view(hybrids), view(links), view(resources), view(ports), view(aliases), view(compute_access), view(shared_bandwidth), view(groups)};
}
const native::Architecture& get_architecture() noexcept { return instance; }
}
