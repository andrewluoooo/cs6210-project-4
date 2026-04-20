#pragma once

#include <vector>
#include <string>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <filesystem>


/* CS6210_TASK: Create your data structure here for storing spec from the config file */
struct MapReduceSpec {
	uint32_t n_workers;
	std::vector<std::string> worker_ipaddr_ports;
	std::vector<std::filesystem::path> input_files;
	std::string output_dir;
	uint32_t n_output_files;
	uint32_t map_kilobytes;
	std::string user_id;
};


/* CS6210_TASK: Populate MapReduceSpec data structure with the specification from the config file */
inline bool read_mr_spec_from_config_file(const std::string& config_filename, MapReduceSpec& mr_spec) {
	std::unordered_map<std::string, std::string> kv;
	std::ifstream in(config_filename);
	std::string line;
	while (std::getline(in, line)) {
		auto eq = line.find("=");
		if (eq == std::string::npos)
			continue;
		std::string key = line.substr(0, eq);
		std::string val = line.substr(eq + 1);
		// feeding everything into the MadeReduceSpec struct
		if (key == "n_workers") {
			// uint32_t
			mr_spec.n_workers = static_cast<uint32_t>(std::stoul(val));
		} else if (key == "worker_ipaddr_ports") {
			// std::vector<std::string>
			// using commas as delimiters
			std::vector<std::string> out;
			std::string item;
			std::stringstream ss(val);
			while (std::getline(ss, item, ',')) {
				out.push_back(item);
			}
			mr_spec.worker_ipaddr_ports = out;
		} else if (key == "input_files") {
			// std::vector<std::string>
			std::vector<std::filesystem::path> out;
			std::string item;
			std::stringstream ss(val);
			while (std::getline(ss, item, ',')) {
				out.push_back(item);
			}
			mr_spec.input_files = out;
			
		} else if (key == "output_dir") {
			// std::string
			mr_spec.output_dir = val;
		} else if (key == "n_output_files") {
			// uint32_t
			mr_spec.n_output_files = static_cast<uint32_t>(std::stoul(val));
		} else if (key == "map_kilobytes") {
			// uint32_t
			mr_spec.map_kilobytes = static_cast<uint32_t>(std::stoul(val));
		} else if (key == "user_id") {
			// std::string
			mr_spec.user_id = val;
		}
	}
	return true;
}


/* CS6210_TASK: validate the specification read from the config file */
inline bool validate_mr_spec(const MapReduceSpec& mr_spec) {
	// make sure # of workers is > 0
	if (!(mr_spec.n_workers > 0)) {
		return false;	
	}
	// make sure # of ip addr ports aligns with # of workers
	if (mr_spec.worker_ipaddr_ports.size() != mr_spec.n_workers) {
		return false;
	}
	if (!(mr_spec.n_output_files > 0)) {
		return false;
	}
	if (!(mr_spec.map_kilobytes > 0)) {
		return false;
	} 
	if (!(mr_spec.input_files.empty())) {
		return false;
	}
	if (mr_spec.output_dir.empty()) {
		return false;
	}
	return true;
}
