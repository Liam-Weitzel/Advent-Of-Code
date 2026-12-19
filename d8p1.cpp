// COMPILED USING: g++ d8p1.cpp -g -o d8p1

#include <algorithm>
#include <iostream>
#include <string>

int main(int argc, char *argv[]) {
  std::string seed = "bdmwrvhq";
  int passwordStart = 1514;
  int passwordLength = 16;

  std::string cur = seed;
  int step = 0;
  while(cur.length() < passwordStart+passwordLength) {
    std::string temp = cur.substr(step, step+1);
    std::reverse(temp.begin(), temp.end());
    cur += temp;
    step++;
  }

  std::cout << cur.substr(passwordStart-1, passwordLength) << std::endl;

  return 0;
}
