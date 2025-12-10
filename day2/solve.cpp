#include <sstream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>

using namespace std;
std::vector<std::string> read(const std::string& path) {
  std::ifstream inputFile(path);
  std::vector<std::string> res;
  std::string line;
  while (std::getline(inputFile, line, ',')) {
    res.push_back(line);
  }
  return res;
}

std::vector<std::string> split(std::stringstream& ss, char delim) {
  string line;
  std::vector<std::string> elems;
  while (std::getline(ss, line, delim)) {
    elems.push_back(line);
  }
  return elems;
}

std::pair<int,int> getRange(const std::string& range) {
  auto stream = std::stringstream(range);
  auto nums = split(stream, '-');
  return {stoi(nums[0]), stoi(nums[1])};
}

bool isInvalid(int x) {
  std::string num = to_string(x);
  int span = 1;
  while (span < num.size() / 2) {
    std::string target = std::string(num.begin(), num.begin() + span);
    int pos = target.size();
    for (int i = target.size(); i < num.size(); i++) {

    }
  }

  return false;
}

bool isInvalidInRange(std::pair<int,int> range, int x) {
  for (int i = range.first; i < range.second; i++) {
    if (isInvalid(i)) 
      return true;
  }
  return false;
}

int main(int argc, char* argv[]) {
  auto input = read(argv[1]);
  for (auto s : input) {
    auto range = getRange(s);
    printf("%d - %d\n", range.second, range.first);
  }
}
