// COMPILED USING: g++ d8p2.cpp -O3 -o d8p2

#include <iostream>
#include <string>

std::string seed = "bdmwrvhq";
int passwordStart = 1514;
int passwordLength = 16;
long long offset = 100000000000000;

long long indexCopied(long long i) {
  long long cur = seed.length();
  int step = 0;
  while(cur < i) {
    step++;
    cur += step;
  }
  return step + (cur - i);
}

int main(int argc, char *argv[]) {

  //we need to do this the O(1) mathy way as input is waaay too big now

  // Step 1:
  // abcde
  // ^    v
  // abcdea

  // Step 2:
  // abcdea
  //  ^^   vv
  // abcdeacb

  // Step 3:
  // abcdeacb
  //   ^^^   vvv
  // abcdeacbedc

  // Step 4:
  // abcdeacbedc
  //    ^^^^    vvvv
  // abcdeacbedccaed

  // Step 5:
  // abcdeacbedccaed
  //     ^^^^^      vvvvv
  // abcdeacbedccaedebcae

  // Step 6:
  // abcdeacbedccaedebcae
  //      ^^^^^^         vvvvvv
  // abcdeacbedccaedebcaecdebca

  // Step 7:
  // abcdeacbedccaedebcaecdebca
  //       ^^^^^^^             vvvvvvv
  // abcdeacbedccaedebcaecdebcaaccdebc

  // Step 8:
  // abcdeacbedccaedebcaecdebcaaccdebc
  //        ^^^^^^^^                  vvvvvvvv
  // abcdeacbedccaedebcaecdebcaaccdebcdeaccdeb

  // Step 9:
  // abcdeacbedccaedebcaecdebcaaccdebcdeaccdeb
  //         ^^^^^^^^^                        vvvvvvvvv
  // abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccde

  // Step 10:
  // abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccde
  //          ^^^^^^^^^^                               vvvvvvvvvv
  // abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccd

  // Step 11:
  // abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccd
  //           ^^^^^^^^^^^                                       vvvvvvvvvvv
  // abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc

  // How do we get character n? Lets say we want to find character 60
  // which step made my character? step 10
  // we know this because seed length + steps 1-11 = 60
  // 5+1+2+3+4+5+6+7+8+9+10 = 60
  // which character did it copy?
  // char 60 was char 10 (because it was reversed)
  // original_position = step + (total_length - position);
  // now we need to keep doing that until we have a character thats actually in the seed...
  // step 3 + (total length 11 - 10) = 4
  // is char 4 in our seed? yes... it's d
  // now repeat for all characters in our password + some smart prev caching?

  for(int i = passwordStart; i < passwordStart+passwordLength; i++) {
    long long copiedIndex = indexCopied(i + offset);
    while(copiedIndex > seed.length()) {
      copiedIndex = indexCopied(copiedIndex);
    }
    std::cout << seed[copiedIndex-1];
  }

  return 0;
}
