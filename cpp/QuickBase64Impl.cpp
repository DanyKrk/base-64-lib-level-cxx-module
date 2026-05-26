#include "QuickBase64Impl.h"

#include <array>
#include <cstdint>

namespace facebook::react {

namespace {

constexpr char kAlphabet[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

constexpr std::array<int8_t, 256> buildDecodeTable() {
  std::array<int8_t, 256> table{};
  for (auto& v : table) {
    v = -1;
  }
  for (int8_t i = 0; i < 64; ++i) {
    table[static_cast<uint8_t>(kAlphabet[i])] = i;
  }
  return table;
}

constexpr auto kDecodeTable = buildDecodeTable();

}

QuickBase64Impl::QuickBase64Impl(
  std::shared_ptr<CallInvoker> jsInvoker
)
  : NativeQuickBase64CxxSpec(std::move(jsInvoker)) {}

std::string QuickBase64Impl::encode(jsi::Runtime& /*rt*/, std::string input) {
  const size_t inputSize = input.size();
  if (inputSize == 0) {
    return {};
  }

  const size_t outputSize = ((inputSize + 2) / 3) * 4;
  std::string output;
  output.resize(outputSize);

  const auto* in = reinterpret_cast<const uint8_t*>(input.data());
  size_t i = 0;
  size_t o = 0;

  while (i + 3 <= inputSize) {
    const uint32_t triple =
        (static_cast<uint32_t>(in[i]) << 16) |
        (static_cast<uint32_t>(in[i + 1]) << 8) |
        static_cast<uint32_t>(in[i + 2]);
    output[o++] = kAlphabet[(triple >> 18) & 0x3F];
    output[o++] = kAlphabet[(triple >> 12) & 0x3F];
    output[o++] = kAlphabet[(triple >> 6) & 0x3F];
    output[o++] = kAlphabet[triple & 0x3F];
    i += 3;
  }

  const size_t remaining = inputSize - i;
  if (remaining == 1) {
    const uint32_t triple = static_cast<uint32_t>(in[i]) << 16;
    output[o++] = kAlphabet[(triple >> 18) & 0x3F];
    output[o++] = kAlphabet[(triple >> 12) & 0x3F];
    output[o++] = '=';
    output[o++] = '=';
  } else if (remaining == 2) {
    const uint32_t triple =
        (static_cast<uint32_t>(in[i]) << 16) |
        (static_cast<uint32_t>(in[i + 1]) << 8);
    output[o++] = kAlphabet[(triple >> 18) & 0x3F];
    output[o++] = kAlphabet[(triple >> 12) & 0x3F];
    output[o++] = kAlphabet[(triple >> 6) & 0x3F];
    output[o++] = '=';
  }

  return output;
}

std::string QuickBase64Impl::decode(jsi::Runtime& rt, std::string input) {
  const size_t inputSize = input.size();
  if (inputSize == 0) {
    return {};
  }
  if (inputSize % 4 != 0) {
    throw jsi::JSError(rt, "Invalid base64 input: length must be a multiple of 4");
  }

  size_t padding = 0;
  if (input[inputSize - 1] == '=') {
    padding++;
  }
  if (inputSize >= 2 && input[inputSize - 2] == '=') {
    padding++;
  }

  const size_t outputSize = (inputSize / 4) * 3 - padding;
  std::string output;
  output.resize(outputSize);

  size_t i = 0;
  size_t o = 0;
  const size_t fullQuads = inputSize / 4 - (padding > 0 ? 1 : 0);

  for (size_t q = 0; q < fullQuads; ++q) {
    const int8_t a = kDecodeTable[static_cast<uint8_t>(input[i])];
    const int8_t b = kDecodeTable[static_cast<uint8_t>(input[i + 1])];
    const int8_t c = kDecodeTable[static_cast<uint8_t>(input[i + 2])];
    const int8_t d = kDecodeTable[static_cast<uint8_t>(input[i + 3])];
    if ((a | b | c | d) < 0) {
      throw jsi::JSError(rt, "Invalid base64 input: non-base64 character");
    }
    const uint32_t triple =
        (static_cast<uint32_t>(a) << 18) |
        (static_cast<uint32_t>(b) << 12) |
        (static_cast<uint32_t>(c) << 6) |
        static_cast<uint32_t>(d);
    output[o++] = static_cast<char>((triple >> 16) & 0xFF);
    output[o++] = static_cast<char>((triple >> 8) & 0xFF);
    output[o++] = static_cast<char>(triple & 0xFF);
    i += 4;
  }

  if (padding > 0) {
    const int8_t a = kDecodeTable[static_cast<uint8_t>(input[i])];
    const int8_t b = kDecodeTable[static_cast<uint8_t>(input[i + 1])];
    if ((a | b) < 0) {
      throw jsi::JSError(rt, "Invalid base64 input: non-base64 character");
    }
    uint32_t triple =
        (static_cast<uint32_t>(a) << 18) |
        (static_cast<uint32_t>(b) << 12);

    if (padding == 1) {
      const int8_t c = kDecodeTable[static_cast<uint8_t>(input[i + 2])];
      if (c < 0) {
        throw jsi::JSError(rt, "Invalid base64 input: non-base64 character");
      }
      triple |= static_cast<uint32_t>(c) << 6;
      output[o++] = static_cast<char>((triple >> 16) & 0xFF);
      output[o++] = static_cast<char>((triple >> 8) & 0xFF);
    } else {
      output[o++] = static_cast<char>((triple >> 16) & 0xFF);
    }
  }

  return output;
}

}
