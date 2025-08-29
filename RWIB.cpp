// Copyright (C) 2025 Heemin

// This program is free software; you can redistribute it and/or
// modify it under the terms of the GNU General Public License
// as published by the Free Software Foundation; either version 2
// of the License, or (at your option) any later version.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.

// You should have received a copy of the GNU General Public License
// along with this program; if not, see <https://www.gnu.org/licenses/>.

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <filesystem>
#include <iomanip>

char showUsage(char* appPath) {
	std::cerr << "Usage:\n"
			  << appPath << " <FILEPATH> READ <DEC/HEX/ASCII> <index> <byte amount>\n"
			  << appPath << " <FILEPATH> WRITE <DEC/HEX/ASCII> <values... or string>\n";
	exit(1);
	
}

int main(int argc, char* argv[]) {
	if (argc < 5)
		showUsage(argv[0]);

	std::string filepath = argv[1];
	std::string mode = argv[2];
	std::string fmt = argv[3];

	if (mode == "READ") {
		if (argc < 6)
			showUsage(argv[0]);

        size_t index = std::stoul(argv[4]);
        size_t amount = std::stoul(argv[5]);

        std::ifstream in(filepath, std::ios::binary);
        if (!in) {
            std::cerr << "Error: Could not open file for reading.\n";
            return 2;
        }

        in.seekg(0, std::ios::end);
        size_t filesize = in.tellg();
        if (index + amount - 1 >= filesize) {
            std::cerr << "Error: Index out of range.\n";
            return 3;
        } // fuck i don't care about the range

        in.seekg(index, std::ios::beg);
        for (size_t i = 0; i < amount && in.good(); i++) {
            unsigned char byte;
            in.read(reinterpret_cast<char*>(&byte), 1);
            if (in.gcount() == 0) break;
			
			if (fmt == "DEC") {
				std::cout << static_cast<int>(byte);

			} else if (fmt == "HEX") {
				std::cout << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(byte);

			} else if (fmt == "ASCII") {
				std::cout << static_cast<char>(byte);

			}
			
            if (i != amount - 1 && fmt != "ASCII") std::cout << " ";
        }
        std::cout << "\n";

	} else if (mode == "WRITE") {
		if (argc < 4) {
			std::cerr << "Usage for WRITE:\n"
					  << argv[0] << " <FILEPATH> WRITE <DEC/HEX/ASCII> <values... or string>\n";
			return 1;
		}

		std::vector<unsigned char> bytes;

		if (fmt == "DEC") {
			for (int i = 4; i < argc; i++) {
				try {
					int val = std::stoi(argv[i]);
					if (val < 0 || val > 255) {
						std::cerr << "Error: Value out of range (0-255).\n";
						return 4;
					}
					bytes.push_back(static_cast<unsigned char>(val));
				} catch (const std::invalid_argument&) {
					std::cerr << "Error: Invalid decimal value.\n";
					return 4;
				}
			}

		} else if (fmt == "HEX") {
			for (int i = 4; i < argc; i++) {
				try {
					unsigned int val;
					std::stringstream ss;
					ss << std::hex << argv[i];
					ss >> val;
					if (val > 255) {
						std::cerr << "Error: Hex value out of range (00-FF).\n";
						return 5;
					}
					bytes.push_back(static_cast<unsigned char>(val));
				} catch (const std::invalid_argument&) {
					std::cerr << "Error: Invalid hexadecimal value.\n";
					return 5;
				}
			}

		} else if (fmt == "ASCII") {
			std::string str_to_write = argv[4];
			for (char c : str_to_write) {
				bytes.push_back(static_cast<unsigned char>(c));
			}
		} else {
			std::cerr << "Error: Invalid format (use DEC, HEX, or ASCII).\n";
			return 6;
		}

		std::filesystem::path p(filepath);
		if (p.has_parent_path()) {
			std::filesystem::create_directories(p.parent_path());
		}

		std::ofstream out(filepath, std::ios::binary | std::ios::app);
		if (!out) {
			std::cerr << "Error: Could not open file for writing.\n";
			return 7;
		}

		out.write(reinterpret_cast<const char*>(bytes.data()), bytes.size());
	} else {
		std::cerr << "Error: Invalid mode (use READ or WRITE).\n";
		return 8;
	}

	return 0;

}