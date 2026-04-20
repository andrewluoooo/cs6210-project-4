#pragma once

#include <vector>
#include "mapreduce_spec.h"
#include <cstdint>
#include <filesystem>
#include <system_error>


/* CS6210_TASK: Create your own data structure here, where you can hold information about file splits,
     that your master would use for its own bookkeeping and to convey the tasks to the workers for mapping */
struct FileShard {
     // you should store the following in FileShard:
     // start_offset
     // end_offset
     // file_path
     uint32_t start_offset;
     uint32_t end_offset;
     uint8_t start_file_index;
     uint8_t end_file_index;
     std::vector<std::string> file_path; // need a vector of file paths because a shard can span multiple files
};


/* CS6210_TASK: Create fileshards from the list of input files, map_kilobytes etc. using mr_spec you populated  */ 
inline bool shard_files(const MapReduceSpec& mr_spec, std::vector<FileShard>& fileShards) {
     // mr_spec.input_files
     // important considerations:
     // a single shard can cover multiple files
     // we are not going to write new shard files

     // read the shard size from mr_spec
     uintmax_t shard_size = mr_spec.map_kilobytes * 1000;

     int i = 0;
     int j = 0;
     // keep on going through files until we have no more left
     while (i < std::size(mr_spec.input_files)) {
          // create a shard
          FileShard shard;
          shard.start_offset = j;
          shard.start_file_index = i;
          // keep iterating until we have filled a shard
          while (j < shard_size) {
               std::error_code ec;
               j += std::filesystem::file_size(mr_spec.input_files.at(i));
               if (j > shard_size) {
                    j -= shard_size;
               }
               // move onto the next file
               i++;
          }
          shard.end_offset = j;
          shard.end_file_index = i;
     }
     return true;
}
