/*-----------------------------------------------------------------------------------
|                                                                                   |
|    a game of Hex with an Artificial Intelligence using normal monte carlo method  |
|    -The ai analyze every candidates on the board and perform 1000 trials per      |
|    candidate to find the best move for itself                                     |
|    -The ai took aproximately 3-4s to figure out the best move                     |
|                                                                                   |
------------------------------------------------------------------------------------*/


#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <random>
#include <algorithm>
#include <array>
using namespace std;
// declare enum class for each cell
enum class Cell : char{empty='.',blue = 'B', red = 'R'};

/*----------------------------------------------------------------------------
|                                                                            |
|    a class to build the board and check for valid neighbours and coordinate|
|    -getSize() : return the size of the board                               |
|    -inBounds() : return true if it is not an invalid coordinate            |
|    -at(): return the color of each cell                                    |
|    -place() : mark the coordinate with the player color                    |   
|    -foreachNeighbours(): check for neignbouring cells                      |
|                                                                            |
-----------------------------------------------------------------------------*/
class hexBoard{
    public:
    hexBoard(): size(11),graph(size*size,Cell::empty){}
    hexBoard(int size):size(size),graph(size*size,Cell::empty){}
    int getSize()const{return size;}
    bool inBounds(int i, int j)const {return i>=0&&i<size&&j>=0&&j<size;}
    Cell at(int i, int j)const {return graph[i*size+j];}
    bool place(int i, int j, Cell c){
        if(!inBounds(i,j) || at(i,j)!= Cell::empty){
            return false;
        }
        graph[i*size+j] = c;
        return true;
    }
    template <class F>
    void foreachNeighbours(int i, int j, F&& f)const{
        static constexpr array<pair<int, int>,6> d{{
            {0,1},{0,-1},{-1,0},{-1,1},{1,-1},{1,0}}};
            for(auto [di,dj] : d){
                int ni = i+di;
                int nj = j+dj;
                if(inBounds(ni,nj)){f(ni,nj);}
            }
    }
    /*void print(){
        for(int i=0; i<size;i++){
            cout<<string(i,' ');
            for(int j=0;j<size;j++){
                cout<<static_cast<char> (at(i,j));
                if(j<size-1){
                    cout<< "-";
                }
            }
            cout<<"\n";
            if(i<size-1){
                cout<<string(i+1,' ');
                for(int j = 0; j<size-1; j++){
                    cout<< "\\ / ";
                }
                cout<<"\\\n";
            }
        }
    }*/
    void print() const {
        cout<<"Blue (B) top-south , Red (R) west-east\n    ";
        for(int col=1;col<=size;col++){
            cout<<setw(3)<<col<<" ";
        }
        cout<<"\n";
        for(int row=0; row< size; row++){
            cout<<string(2*row,' ')<<setw(3)<<row+1<<"  ";
            for(int col=0; col<size; col++){
                cout<<static_cast<char> (graph[row*size+col]);
                if(col<size-1){
                    cout<< " - ";
                }
            }
            cout<<"\n";
            if(row<size-1){
                cout<<string(2*row+6,' ');
                for(int col=0;col<size;col++){
                    cout<<"\\";
                    if(col<size-1){cout<<" / ";}
                }
                cout<<"\n";
            }
        }
    }
    private:
    int size;
    vector<Cell> graph;
};

/*---------------------------------------------------------------
|                                                               |
|    a function using DFS(depth first search) to find the winner|
|                                                               |
---------------------------------------------------------------*/

bool hasWon(const hexBoard& g, Cell player){
    int n = g.getSize();
    vector <bool> seen(n*n, false);
    vector <pair<int,int>> stack;
    bool blue = (player == Cell::blue);
    for(int k=0; k<n; k++){
        int i = (blue? 0 : k), j = (blue? k : 0);
        if(g.inBounds(i,j)&&g.at(i,j) == player){stack.push_back({i,j}); seen[i*n+j] = true;}
    }
    while(!stack.empty()){
        auto [i,j] = stack.back(); stack.pop_back();
        if(blue? i == n-1 : j == n-1){return true;}
        g.foreachNeighbours(i, j , [&](int ni, int nj){
            if(g.at(ni,nj) == player && !seen[ni*n+nj]){
                seen[ni*n+nj] = true;
                stack.push_back({ni,nj});
            }
        });
    }
    return false;
}
/*class MonteCarloAI{
    private:

    int trials;
    hexBoard& graph;
    Cell aiColor;
    mt19937 rng;
    vector<pair<int,int>> legalMoves;

    public:
    MonteCarloAI(Cell aiColor,hexBoard& g):trials(1000),aiColor(aiColor),graph(g),rng(random_device{}()){}
    void findLegal(){
        legalMoves.clear();
        auto cell = graph.get_Cell();
        for(int i = 0;i<(graph.getSize()*graph.getSize());i++){
            if(cell[i] == Cell::empty){
            legalMoves.push_back({i/graph.getSize(),i%graph.getSize()});
            }
        }
    }
    pair<int,int> chooseMove(){
        findLegal();

        if(legalMoves.empty()){
            return {-1,-1};
        }

        double mostWinRateCandidate = -1;
        pair<int,int> bestMove = legalMoves[0];

        for(auto candidate : legalMoves){
            graph.place(candidate.first,candidate.second,aiColor);
            auto remainingMoves = legalMoves;
            remainingMoves.erase(remove(remainingMoves.begin(),
                                        remainingMoves.end(),
                                        candidate),
                                remainingMoves.end());

            int wins = 0;
            for(int i=0;i<trials;i++){
                auto moves = remainingMoves;
                shuffle(moves.begin(),moves.end(),rng);
                Cell currentPlayer = (aiColor == Cell::blue) ? Cell::red : Cell::blue;
                for(auto move : moves){
                    graph.place(move.first,move.second,currentPlayer);
                    currentPlayer == Cell::red? currentPlayer = Cell::blue : currentPlayer = Cell::red;
                }
                if(hasWon(graph,aiColor)){
                    wins++;
                }
                for(auto move: moves){
                    graph.unplace(move.first,move.second);
                }
            }
            double winRate = static_cast<double>(wins) / trials;
            if(winRate>mostWinRateCandidate){
                mostWinRateCandidate = winRate;
                bestMove = candidate;
            }
            graph.unplace(candidate.first,candidate.second);
        }
        return bestMove;
    }
};*/

/*-----------------------------------------------------------------------------
|                                                                             |
|    The heart of the AI                                                      |  
|    - use monte carlo method to simulate candidates                          |
|    - find the best candidate                                                |  
|    - place it on the board                                                  |      
|    - it first copy the main board, place a candidate on the board           |  
|    simulate 1000 trials randomly placing B and R,                           |  
|    pick the candidate with the most winrate                                 |  
|    - during each trials, the AI play both B and R alternating untill        |  
|    every cell is not empty                                                  |  
|    - check who win, if the aiColor is blue and blue win, increment win      |  
|    - finally calculate the winrate and check with previous winrate(bestRate)|
|    - if it higher than previous, it reassign bestRate to the new one        |  
|    - finally return the best move(as a pair<int,int>)                       |  
|                                                                             |
-----------------------------------------------------------------------------*/
class MonteCarloAI2{
    private:
    int trials;
    Cell aiColor;
    mt19937 rng;
    public:
    MonteCarloAI2(Cell aiColor):trials(1000),aiColor(aiColor),rng(random_device{}()){}
    Cell opponent(Cell p){return p == Cell::red? Cell::blue : Cell::red;}
    pair<int,int> chooseMove(const hexBoard& g){
        int n = g.getSize();
        vector<pair<int,int>> empties;
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                if(g.at(i,j)==Cell::empty){
                    empties.push_back({i,j});
                }
            }
        }
        if(empties.empty()){
            return {-1,-1};
        }
        pair<int,int> best = empties[0];
        double bestRate = -1;
        for(size_t c = 0;c<empties.size();c++){
            hexBoard base = g;
            base.place(empties[c].first,empties[c].second,aiColor);
            vector<pair<int,int>> rest;
            for(int k=0;k<empties.size();k++){
                if(k!=c){
                    rest.push_back(empties[k]);
                }
            }
            int win = 0;
            for(int i=0; i<trials; i++){
                hexBoard sim = base;
                shuffle(rest.begin(),rest.end(),rng);
                Cell p = opponent(aiColor);
                for(auto [ni,nj] : rest){
                    sim.place(ni,nj,p);
                    p = opponent(p);
                }
                if(hasWon(sim,aiColor)){
                    win++;
                }
            }
            double winRate = static_cast<double>(win) / trials;
            if(winRate>bestRate){
                bestRate = winRate;
                best = empties[c];
            }
        }
        return best;
    }
};
/*------------------------------------------------------------------------------------------    
|                                                                                          |                 
|    the main is in charge of letting the player choose the color and manage player input  | 
|    - print the board                                                                     | 
|    - prompt user to enter i and j                                                        |         
|    - check inputs                                                                        | 
|    - let ai play its best move                                                           |
|    - repeat until one of the player complete a line                                      |
|                                                                                          |
------------------------------------------------------------------------------------------*/
int main(){
    int i,j;
    char choice;

    Cell aiColor;
    Cell humanColor;

    hexBoard h(11);

    cout<<"Choose color: 'B'(blue) , 'R'(red): ";
    cin>>choice;
    if(choice=='B'||choice == 'b'){
        humanColor = Cell::blue;
        aiColor = Cell::red;
    }else if(choice == 'R'|| choice == 'r'){
        aiColor = Cell::blue;
        humanColor = Cell::red;
    }else{
        cout<<"Invalid choice!\n";
        return 1;
    }
    MonteCarloAI2 ai(aiColor);
    Cell currentPlayer = Cell::blue;
    while(true){
        h.print();
        if(currentPlayer == humanColor){
            cout<<"Your turn "<<static_cast<char>(humanColor)<<"\n";
            cout<<"Enter a coordinate (1-"<<h.getSize()<<"): ";
            if(!(cin>>i>>j)){
                cout<<"Invalid input!"<<endl;
                return 1;
            }
            if(!h.place(i-1,j-1,humanColor)){
                cout<<"Invalid input!"<<endl;
                continue;
            }
        }else{
            cout<<"AI is thinking..."<<endl;

            auto aiMove = ai.chooseMove(h);

            if(aiMove.first==-1){
                cout<<"No legal move available!";
                break;
            }

            h.place((aiMove.first),(aiMove.second),aiColor);

            cout<<"AI play at row "<<aiMove.first+1<< ", column "<<aiMove.second+1<<"\n";

        }
        if(hasWon(h,currentPlayer)){
            h.print();
            if(currentPlayer==humanColor){
                cout<<"You Win!"<<endl;
            }else{
                cout<<"AI Win!"<<endl;
            }
            break;
        }
        currentPlayer = ai.opponent(currentPlayer);
    }
    return 0;
}