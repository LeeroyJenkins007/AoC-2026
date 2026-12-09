#include "foggyForest.hpp"


using namespace std;

unsigned int flatSquares(size_t row, size_t col, int n, int m, const vector<string>& forrest){
    unsigned int squares = 0;
    int dist = 0;
    if(forrest[row][col] == '#' && col != n-1){
        DBG("Flat anchor at: [" << col << ", " << row << "]");
        for(size_t nextTree = 1; nextTree < n-col; nextTree++){
            if(forrest[row][col+nextTree] == '#'){
                dist = nextTree; //purely more readable
                if(row+dist < m && forrest[row+dist][col] == '#' && forrest[row+dist][col+dist] == '#'){
                    squares++;
                }
            }
        }
        DBG("Found " << squares << " squares!");
    }
    return squares;
}

unsigned int geometricSquares(size_t row, size_t col, int n, int m, const vector<string>& forrest){
    unsigned int squares = 0;
    tuple<int, int> u, v;
    tuple<size_t, size_t> A, B, C, D;

    int b_x, b_y, c_x, c_y, d_x, d_y;

    if(forrest[row][col] == '#' && col != n-1){

        A = std::make_tuple(col, row);
        DBG("Anchor at: [" << std::get<0>(A) << ", " << std::get<1>(A) << "]");

        for(size_t deltaY = 0; deltaY < m-row; deltaY++){
            for(size_t deltaX = 1; deltaX < n-col; deltaX++){
                if(forrest[row+deltaY][col+deltaX] == '#'){
                    //Found a B
                    u = std::make_tuple(deltaX, deltaY);
                    B = std::make_tuple(col + std::get<0>(u), row + std::get<1>(u));
                    b_x = std::get<0>(B);
                    b_y = std::get<1>(B);
                    DBG("B at: [" << b_x << ", " << b_y << "]");
                    DBG("Sanity Check, B is a " << forrest[b_y][b_x]);

                    //derive C & D
                    v = std::make_tuple(-deltaY, deltaX);
                    C = std::make_tuple(col + std::get<0>(v), row + std::get<1>(v));
                    c_x = std::get<0>(C);
                    c_y = std::get<1>(C);
                    DBG("c_y: " << c_y << " m: " << m);
                    if(c_x < 0 || c_x > col || c_y >= m || c_y <= row || forrest[c_y][c_x] == '.')
                        continue;
                    DBG("C at: [" << c_x << ", " << c_y << "]");
                    DBG("Sanity Check, C is a " << forrest[c_y][c_x]);

                    D = std::make_tuple(col + std::get<0>(u) + std::get<0>(v), row + std::get<1>(u) + std::get<1>(v));
                    d_x = std::get<0>(D);
                    d_y = std::get<1>(D);
                    if(d_x < 0 || d_x >= n || d_y < b_y || d_y >= m || forrest[d_y][d_x] == '.')
                        continue;
                    DBG("D at: [" << d_x << ", " << d_y << "]");
                    DBG("Sanity Check, D is a " << forrest[d_y][d_x]);

                    squares++;
                }
            }
        }
        DBG("Found " << squares << " squares!");
    }
    return squares;
}

void foggyForest(string filename) {
    std::vector<string> forrest;
    std::ifstream file(filename);

    cout << "Day 3: Foggy Forest!" << endl;

    int n = 0, m = 0;
    string treeRow;
    while (file >> treeRow){
        if(n == 0 && m == 0){
            n = treeRow.size();
        }
        forrest.push_back(treeRow);
        m++;
    }

    DBG("Size of Forrest: " << m << " x " << n);

    size_t dist = 0;
    unsigned int treeSquares = 0;

    /*
    //For preservation sake, but not double running things, this was a part 1 only code
    for(size_t row = 0; row < m; row++){
        for(size_t col = 0; col < n; col++){
            if(forrest[row][col] == '#' && col != n-1){
                for(size_t nextTree = 1; nextTree < n-col; nextTree++){
                    if(forrest[row][col+nextTree] == '#'){
                        dist = nextTree; //purely more readable
                        if(row+dist < m && forrest[row+dist][col] == '#' && forrest[row+dist][col+dist] == '#'){
                            treeSquares++;
                        }
                    }
                }
            }
        }
    }
    */

    for(size_t row = 0; row < m-1; row++){
        for(size_t col = 0; col < n-1; col++){
            if(col == 0){
                treeSquares += flatSquares(row, col, n, m, forrest);
                continue;
            }
            treeSquares += geometricSquares(row, col, n, m, forrest);
        }
    }

    cout << "Number of Tree Squares: " << treeSquares << endl;
}