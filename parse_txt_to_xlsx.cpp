/*
Accepts a specific file upload via the terminal
*/

#include <iostream>
#include <string>
#include <fstream>
#include <OpenXLSX.hpp>
#include <sstream>
#include <iomanip>
#include <ios>

using namespace std;
using namespace OpenXLSX;

int main(int argc, char *argv[]) {
  if (argc != 2) {
    cout << "Missing filename!!" << endl;
    cout << "Usage: " << "./file_parser" << " <filename>" << endl;
    return EXIT_FAILURE;
  }
  string line;
  ifstream myFile(argv[1]);

  int n_lines = 0;

  if (myFile.is_open()) {
    while (getline(myFile, line)) {
      n_lines++;
    }
  } else {
    cout << "Unable to open file" << endl;
    return EXIT_FAILURE;
  }

  myFile.clear();
  myFile.seekg(0, std::ios::beg); 

  n_lines -= 4;

  XLDocument doc;
  doc.create("sheet.xlsx", XLForceOverwrite);
  auto wks = doc.workbook().worksheet("Sheet1");

  wks.cell("A1").value() = "CARD NUMBER";
  wks.cell("B1").value() = "ARN NUMBER";
  wks.cell("C1").value() = "DATE";
  wks.cell("D1").value() = "AMOUNT";
  wks.cell("E1").value() = "NARRATION";

  if (myFile.is_open()) {
    myFile.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    int j = 0, skip = 2, wordCount = 0, rowNumber = 2;

    while ((getline(myFile, line) && j++ < n_lines)) {
      string s, card_number, arn_number, date, amount, narration;

      card_number.reserve(16);
      arn_number.reserve(22);
      date.reserve(4);
      amount.reserve(12);
      narration.reserve(50);
  
      if (skip == 2) {
        for (int i = 0; i < line.size(); i++) {
          if (!isspace(line[i])) {
            s.push_back(line[i]);
          } else if (!s.empty()) {
            if (wordCount == 0) {
              card_number.append(s.substr(4, 16));
            } else if (wordCount == 1) {
              arn_number.append(s.substr(0, 22));
              date.append(s.substr(31, 4));
              amount.append(s.substr(35, 12));
              narration.append(s.substr(65, 2));
            } else if (wordCount == 2) {
              narration += " " + s;
            }
            s.clear();
            wordCount++;

            if (wordCount > 2) break;
          }
        }

        stringstream stream;
        stream << std::fixed << std::setprecision(2) << (std::stod(amount) / 100.0);
        amount = stream.str();

        std::string rowStr = std::to_string(rowNumber++);

        wks.cell("A" + rowStr).value() = card_number;
        wks.cell("B" + rowStr).value() = arn_number;
        wks.cell("C" + rowStr).value() = date;
        wks.cell("D" + rowStr).value() = amount;
        wks.cell("E" + rowStr).value() = narration;

        card_number.clear();
        arn_number.clear();
        date.clear();
        amount.clear();
        narration.clear();

        skip = 0;
        wordCount = 0;
      } else skip++;

      if (!s.empty()) {
        s.clear();
      }
      
      wordCount = 0;
    }
    myFile.close();
    doc.save();
  } else {
    cout << "Unable to open file" << endl;
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
