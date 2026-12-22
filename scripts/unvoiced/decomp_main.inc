// Appended after the translated bodies by build.sh.
template <class T, class... A> T lift_call_args(unsigned long addr, A... a) {
  uint64_t r[8] = {(uint64_t)a...};
  switch (addr) {
  case 0x3feda4UL: return asm_3feda4(r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7], 0, 0, 0, 0, 0, 0, 0, 0);
  case 0x3ff468UL: return asm_3ff468(r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7], 0, 0, 0, 0, 0, 0, 0, 0);
  case 0x8bf6f4UL: {  // zlib uncompress(dest, &destLen, source, sourceLen)
    uLongf len = *(unsigned long *)r[1];
    int rc = uncompress((Bytef *)r[0], &len, (const Bytef *)r[2], (uLong)r[3]);
    *(unsigned long *)r[1] = len;
    return T{(uint64_t)(int64_t)rc, 0};
  }
  }
  std::fprintf(stderr, "decomp_tool: unexpected call to 0x%lx\n", addr);
  std::exit(3);
}

int main(int argc, char **argv) {
  if (argc < 2) { std::fprintf(stderr, "usage: decomp_tool <libMyGame.so>\n"); return 2; }
  FILE *so = std::fopen(argv[1], "rb");
  if (!so) { std::perror(argv[1]); return 2; }
  std::fseek(so, 0, SEEK_END); g_so.resize(std::ftell(so)); std::fseek(so, 0, SEEK_SET);
  if (std::fread(g_so.data(), 1, g_so.size(), so) != g_so.size()) return 2;
  std::fclose(so);
  char path[4096]; long off;
  while (std::scanf("%4095s %ld", path, &off) == 2) {
    FILE *f = std::fopen(path, "rb");
    std::vector<unsigned char> in;
    if (f) { std::fseek(f, 0, SEEK_END); in.resize(std::ftell(f)); std::fseek(f, 0, SEEK_SET);
             if (std::fread(in.data(), 1, in.size(), f) != in.size()) in.clear(); std::fclose(f); }
    uint32_t size = 0xffffffffu;
    std::vector<unsigned char> out;
    if (off >= 0 && (size_t)off + 16 <= in.size()) {
      const unsigned char *hdr = in.data() + off;
      int32_t n; std::memcpy(&n, hdr + 8, 4);
      if (n >= 0 && n < (64 << 20)) {
        out.resize((size_t)n + 64);
        lift_x01 r = asm_3fec8c((uint64_t)(uintptr_t)hdr, (uint64_t)(uintptr_t)out.data(), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        if (r.a & 1) size = (uint32_t)n;
      }
    }
    std::fwrite(&size, 4, 1, stdout);
    if (size != 0xffffffffu) std::fwrite(out.data(), 1, size, stdout);
    std::fflush(stdout);
  }
  return 0;
}
