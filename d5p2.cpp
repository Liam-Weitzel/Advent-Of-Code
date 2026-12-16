// COMPILED USING: g++ d5p2.cpp -g -o d5p2

#include <iostream>
#include <numeric>
#include <set>
#include <string>
#include <vector>

int replaceDig(int num, int oldDigit, int newDigit) {
  if (num == 0)
    return 0;
  int digit = num % 10;
  if (digit == oldDigit)
    digit = newDigit;
  return replaceDig(num / 10, oldDigit, newDigit) * 10 + digit;
}

int decimalToOctal(int n) {
  if (n == 0)
    return 0;
  int octalNum[100];
  int i = 0;

  while (n > 0) {
    octalNum[i++] = n % 8;
    n /= 8;
  }

  int octalInt = 0;
  for (int j = i - 1; j >= 0; j--)
    octalInt = octalInt * 10 + octalNum[j];

  return octalInt;
}

int op(std::string button, int num) {
  int ret = 0;
  if (button == "9")
    ret = num * 10 + 9;
  if (button == "bksp")
    ret = num / 10;
  if (button == "oct")
    ret = decimalToOctal(num);
  if (button == "1->9")
    ret = replaceDig(num, 1, 9);
  if (button == "4")
    ret = num * 10 + 4;
  if (button == "/3")
    ret = num / 3;
  if (button == "*7")
    ret = num * 7;
  if (button == "*9")
    ret = num * 9;
  if (button == "0->7")
    ret = num == 0 ? 7 : replaceDig(num, 0, 7);
  return ret > 9999 ? num : ret;
}

void dfs(int num, std::vector<std::string> &buttons, std::set<int> &seen,
         int depth) {
  if(seen.find(num) != seen.end()) return;
  seen.insert(num);
  if (depth >= 100000000)
    return;

  for (std::string i : buttons)
    dfs(op(i, num), buttons, seen, depth + 1);

  return;
}

int main(int argc, char *argv[]) {
  std::vector<std::string> buttons = {"9",  "bksp", "oct", "1->9", "4",
                                      "/3", "*7",   "*9",  "0->7"};
  std::set<int> seen;
  dfs(0, buttons, seen, 0);
  std::cout << std::accumulate(seen.begin(), seen.end(), 0) << std::endl;
  return 0;
}
