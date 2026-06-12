# TEXT-TO-XLSX PARSER

This software is designed to parse a specific type of text file and extract specific file contents written to an XLSX file.

### Dependencies

- OpenXLSX (https://github.com/troldal/OpenXLSX#build-the-openxlsx-library)

### Running the software

- To compile the software, run the following command
  g++ -std=c++17 -I./OpenXLSX/OpenXLSX -I./OpenXLSX/build/OpenXLSX parse_txt_to_xlsx.cpp -o parse_txt_to_xlsx ./OpenXLSX/build/output/libOpenXLSX.a ./OpenXLSX/build/output/libpugixml.a ./OpenXLSX/build/output/libminiz.a
- Run the software using the following format: ./parse_txt_to_xlsx <FILEPATH>

