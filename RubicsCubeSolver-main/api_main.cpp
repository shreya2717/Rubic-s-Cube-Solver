#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <chrono>
#include "Modal/GenericRubiksCube.h"
#include "Modal/RubiksCube3dArray.cpp"
#include "Solver/BFSSolver.h"
#include "Solver/DFSSolver.h"
using namespace std;
int main(int argc, char* argv[]) {
    RubiksCube3dArray cube;
    unordered_map<string, MOVE> moveMap = {
        {"U", MOVE::U}, {"U'", MOVE::UPRIME}, {"U2", MOVE::U2},
        {"D", MOVE::D}, {"D'", MOVE::DPRIME}, {"D2", MOVE::D2},
        {"L", MOVE::L}, {"L'", MOVE::LPRIME}, {"L2", MOVE::L2},
        {"R", MOVE::R}, {"R'", MOVE::RPRIME}, {"R2", MOVE::R2},
        {"F", MOVE::F}, {"F'", MOVE::FPRIME}, {"F2", MOVE::F2},
        {"B", MOVE::B}, {"B'", MOVE::BPRIME}, {"B2", MOVE::B2}
    };
    string algorithm = argc > 1 ? argv[1] : "BFS";
    for (int i = 2; i < argc; i++) {
        string move = argv[i];
        if (!moveMap.count(move)) {
            cerr << "Invalid move: " << move << endl;
            return 1;
        }
        cube.move(moveMap.at(move));
    }
    vector<MOVE> solution;
    auto start = chrono::steady_clock::now();
    if (algorithm == "BFS") {
        BFSSolver<RubiksCube3dArray,
                   RubiksCube3dArray::Hash3D> solver(cube);
        solution = solver.solve();
    }
    else if (algorithm == "DFS") {
        DFSSolver<RubiksCube3dArray,
                   RubiksCube3dArray::Hash3D> solver(cube, 4);
        solution = solver.solve();
    }
    else {
        cerr << "Unsupported algorithm" << endl;
        return 1;
    }
    auto end = chrono::steady_clock::now();
    double elapsed =
        chrono::duration<double, milli>(end - start).count();
    for (auto move : solution) {
        cube.move(move);
    }
    cout << "RESULT_JSON:{";
    cout << "\"success\":" 
         << (cube.isSolved() ? "true" : "false");
    cout << ",\"algorithm\":\"" << algorithm << "\"";
    cout << ",\"move_count\":" << solution.size();
    cout << ",\"execution_time_ms\":" << elapsed;
    cout << ",\"solution\":[";
    for (size_t i = 0; i < solution.size(); i++) {
        if (i > 0) cout << ",";
        cout << "\"" << cube.getMove(solution[i]) << "\"";
    }
    cout << "]}" << endl;
    return cube.isSolved() ? 0 : 1;
}
