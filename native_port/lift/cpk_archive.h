#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

// Minimal, read-only CRI CPK archive reader + CRILAYLA decompressor, used to serve the game's
// soundData.cpk/movieData.cpk/discData.cpk archives on the host. This bypasses the original CRI
// File System (criFs) middleware entirely: criFsBinder_Create/BindCpk/GetStatus and the
// criFs_ExecuteMain cooperative scheduler are not reimplemented. Instead the archive's table of
// contents is parsed eagerly and files are read synchronously with stdio.
//
// This game's archives use CRI's ITOC (ID-indexed) layout: EnableFileName=0 in the header table,
// so entries have no filename, only a numeric ID; per-entry byte offsets are not stored either and
// must be reconstructed by walking entries in ascending ID order from ContentOffset, incrementally
// advancing by each entry's (alignment-padded) compressed size -- see FanTranslatorsInternational/
// Kuriimu2's ReadItocTable for the reference this follows. The named-TOC layout (filename-indexed,
// explicit per-entry offsets) is also supported for completeness, in case a future archive uses it.
//
// Format references (binary layout verified against the project's real .cpk files):
//  - CRI "@UTF" table format: vgmstream src/util/cri_utf.c (big-endian table, schema/rows/strings/data
//    sections).
//  - CPK container (header table fields ContentOffset/TocOffset/ItocOffset, ITOC "CpkItocInfo" row
//    with nested DataL/DataH UTF tables keyed by ID, TOC row fields DirName/FileName/FileOffset/
//    FileSize/ExtractSize): FanTranslatorsInternational/Kuriimu2, plugins/Criware/plugin_criware/
//    Archives/Cpk.cs.
//  - CRILAYLA compressed-file container and backwards LZ77 decoder: Youjose/CriCodecs,
//    CriCodecs/src/cpk/crilayla.cpp.

namespace valkyrie::cpk {

struct Entry {
    std::uint64_t offset = 0;            // absolute byte offset of the (possibly compressed) file in the archive
    std::uint32_t compressed_size = 0;    // bytes stored in the archive
    std::uint32_t decompressed_size = 0;  // size after CRILAYLA decompression; equals compressed_size when stored raw
};

class Archive {
public:
    // Opens and indexes the archive at `path`. Returns false (with no entries) on any format or I/O
    // error; the archive is then unusable but does not throw.
    bool open(const std::string &path);

    // Case-sensitive lookup by bare filename, for archives with a named TOC.
    const Entry *find(const std::string &filename) const;

    // Lookup by numeric ID, for archives with an ID-only ITOC (this game's soundData/movieData/
    // discData archives).
    const Entry *find_by_id(std::uint32_t id) const;

    // Reads and (if needed) CRILAYLA-decompresses a file's bytes.
    std::vector<unsigned char> read(const Entry &entry) const;

    bool is_open() const { return file_ != nullptr; }
    const std::string &path() const { return path_; }
    std::size_t file_count() const { return entries_.size() + id_entries_.size(); }

private:
    std::string path_;
    void *file_ = nullptr;  // FILE*, opaque here to avoid pulling <cstdio> into this header
    std::unordered_map<std::string, Entry> entries_;
    std::unordered_map<std::uint32_t, Entry> id_entries_;
};

}  // namespace valkyrie::cpk
