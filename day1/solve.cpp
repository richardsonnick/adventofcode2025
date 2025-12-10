#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>

using namespace std;

std::vector<std::string> readMoves(const std::string& path) {
  std::ifstream inputFile(path);
  std::vector<std::string> res;
  std::string line;
  while (std::getline(inputFile, line)) {
    res.push_back(line);
  }
  return res;
}

int chartoint(char c) {
  return c - '0';
}

int getMoveScale(const std::string& m) {
  char dir = m[0];
  std::string sizeStr = std::string(m.begin() + 1, m.end());
  int scale = atoi(sizeStr.c_str());
  if (dir == 'L') {
    return scale * -1;
  }
  return scale;
}

int doMove(const int moveScale, int pos) {
  int newPos = (pos + moveScale) % 100; 
  if (newPos < 0) {
    newPos = 100 + newPos; 
  }
  return newPos;
}

struct State {
  int c = 0;
  int pos = 50; // u start at 50
};

State wouldClickAnalog(const int moveScale, const State state) {
  State newState {
    .c=state.c,
    .pos=state.pos
  };

  for (int i = 0; i < abs(moveScale); i++) {
    if (moveScale > 0) {
      newState.pos++;
    } else {
      newState.pos--;
    }
    if (newState.pos > 99) {
      newState.pos = 0;
      newState.c++;
    } else if (newState.pos < 0) {
      newState.pos = 99;
    } else if (newState.pos == 0) {
      newState.c++;
    }
  }

  return newState;
}

const int LAMBDA = 100;
State wouldClick(const int moveScale, const State state) {
  int d;
  if (moveScale < 0) {
    d = state.pos;
  } else {
    d = abs(LAMBDA - state.pos);
  }
  int k = abs(abs(moveScale) - d);

  State newState{
    .c=state.c,
    .pos=state.pos
  };

  printf("\nfugg %d %d %d %d\n", d, k, LAMBDA, moveScale);

  if (k >= 0) newState.c++;
  newState.c += abs(k / LAMBDA);
  if (moveScale < 0) {
    newState.pos = LAMBDA - (k % LAMBDA); 
  } else {
    newState.pos = (k % LAMBDA);
  }
  return newState;
}

int main(int argc, char* argv[]) {
  auto moves = readMoves(argv[1]);
  int pos = 50;
  int timesZero = 0;
  int i = 0;
  State state;
  for (std::string move : moves) {
    i++;
    printf("%s : ", move.c_str());
    int moveScale = getMoveScale(move);
    state = wouldClickAnalog(moveScale, state);
    printf("State c=%d , pos=%d\n", state.c, state.pos);
  }
  printf("Times zero: %d\n", state.c);
  return 0;
}
