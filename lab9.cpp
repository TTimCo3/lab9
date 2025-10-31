#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

int numDigits(int x){
    int digits = 0;
    if(x==0){
        digits=1;
        return digits;
    }
    while(x>0){
        x/=10;
        digits++;
    }
    return digits;
}

int getMax(vector<vector<int>>& m, int n){
    int max = 0;
    for(int i = 0; i<n; i++){
        for(int j = 0; j<n; j++){
            if(abs(m[i][j])>max){
                max=abs(m[i][j]);
            }
        }
    }
    return max;
}

void printMatrix(vector<vector<int>>& m, int n, int max){
    int w_max = numDigits(max);
    for(int i = 0; i<n; i++){
        for(int j = 0; j<n; j++){
            int width = numDigits(m[i][j]);
            while(w_max>width){
                cout << "0";
                width++;
            }
            cout << m[i][j] << " ";
        }
        cout << endl;
    }
}

int readMatrices(string& filename, vector<vector<int>>& A, vector<vector<int>>& B){
    string line;
    int n = 0;
    ifstream myfile (filename);
    if (myfile.is_open()) {
        getline(myfile,line);
        n = stoi(line);
        int i = 0;
        while (getline(myfile,line)){
            if (line.empty()){
                continue;
            }
            if (i<n){
                vector<string> str_row;
                vector<int> int_row;
                int start = 0;
                size_t first = line.find(' ');
                while (first != string::npos){
                    str_row.push_back(line.substr(start, first - start));
                    start = ++first;
                    first = line.find(' ', start);
                }
                str_row.push_back(line.substr(start));
                for(int num_ind = 0; num_ind<n; num_ind++){
                    int_row.push_back(stoi(str_row[num_ind]));
                }
                A.push_back(int_row);
            }
            else {
                vector<string> str_row;
                vector<int> int_row;
                int start = 0;
                size_t first = line.find(' ');
                while (first != string::npos){
                    str_row.push_back(line.substr(start, first - start));
                    start = ++first;
                    first = line.find(' ', start);
                }
                str_row.push_back(line.substr(start));
                for(int num_ind = 0; num_ind<n; num_ind++){
                    int_row.push_back(stoi(str_row[num_ind]));
                }
                B.push_back(int_row);
            }
            i++;
        }
        myfile.close();
    }
    else{ 
        cout << "Unable to open file";
        cout << endl;
        return -1;
    }
    int max = 0;
    if (getMax(A,n) > getMax(B,n)) max = getMax(A,n);
    else max = getMax(B,n);
    cout << "Matrix A:";
    cout << endl;
    printMatrix(A, n, max);
    cout << endl;
    cout << "Matrix B:";
    cout << endl;
    printMatrix(B, n, max);
    return n;
}

void add_matrix(vector<vector<int>>& A, vector<vector<int>>& B, int n){
    vector<vector<int>> C;
    for(int i=0; i<n; i++){
        vector<int> row;
        for(int j=0; j<n; j++){
            row.push_back(A[i][j] + B[i][j]);
        }
        C.push_back(row);
    }
    cout << endl;
    cout << "Matrix addition result: ";
    cout << endl;
    printMatrix(C,n, getMax(C,n));
    cout << endl;
}

void mult_matrix(vector<vector<int>>& A, vector<vector<int>>& B, int n){
    vector<vector<int>> C;
    for(int a_row=0; a_row<n; a_row++){
        vector<int> c_row;
        for(int i=0; i<n; i++){
            int value=0;
            for(int j=0; j<n; j++){
                value=value+(A[a_row][j]*B[j][i]);
            }
            c_row.push_back(value);
        }
        C.push_back(c_row); 
    }
    cout << "Matrix multiplication result: ";
    cout << endl;
    printMatrix(C,n, getMax(C,n));
    cout << endl;
}

void diagonal_matrix(vector<vector<int>>& A, int n){
    int d1=0;
    int d2=0;
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            if((j%n)-i==0){
                d1+=A[i][j];
            }
            if((j%n)+i==(n-1)){
                d2+=A[i][j];
            }
        }
    }
    cout << "Main diagonal: " << d1 << endl;
    cout << "Secondary diagonal: " << d2 << endl;
}

void swap_rows(vector<vector<int>>& A, int r1, int r2, int n){
    vector<int> temp = A[r1];
    A[r1] = A[r2];
    A[r2] = temp;
    cout << "Matrix A with swapped rows: " << endl;
    printMatrix(A,n, getMax(A,n));
    cout << endl;
}

void swap_cols(vector<vector<int>>& B, int c1, int c2, int n){
    vector <int> temp;
    for(int i=0; i<n; i++){
        temp.push_back(B[i][c1]);
    }
    for(int i=0; i<n; i++){
        B[i][c1]=B[i][c2];
    }
    for(int i=0; i<n; i++){
        B[i][c2] = temp[i];
    }
    cout << "Matrix B with swapped columns: " << endl;
    printMatrix(B,n, getMax(B,n));
    cout << endl;
}

void swap_ele(vector<vector<int>>& m, int r, int c, int val, int n){
    m[r][c]=val;
    printMatrix(m,n,getMax(m,n));
    cout << endl;
}

int main()
{
    vector<vector<int>> A; 
    vector<vector<int>> B;
    cout << "Enter the name of the file: ";
    string name;
    cin >> name;
    cout << endl;
    cout << endl;
    int n=readMatrices(name, A,B);

    if(n==-1){
        return -1;
    }
    add_matrix(A, B, n);

    mult_matrix(A, B, n);

    cout << "Diagonal sums for Matrix A:" << endl;
    diagonal_matrix(A, n);
    
    cout << endl;
    cout << "Diagonal sums for Matrix B:" << endl;
    diagonal_matrix(B, n);

    cout << endl;
    cout << "Now swap rows for Matrix A. Enter the index of the first row you'd like to swap:  ";
    int row1;
    int row2;
    int exit=0;
    while(exit==0){
        cin >> row1;
        if(row1>=n || row1<0){
            cout << endl << "not within valid bounds, try again: ";
        }
        else exit++;
    }
    cout << endl;
    cout << "Now enter the index for the other row: ";
    while(exit==1){
        cin>>row2;
        if(row2>=n || row2<0){
            cout << endl << "not within valid bounds, try again: ";
        }
        else exit++;
    }
    cout << endl;
    swap_rows(A, row1, row2, n);

    cout << "Now swap columns for Matrix B. Enter the index of the first column you'd like to swap:  ";
    int col1;
    int col2;
    exit=0;
    while(exit==0){
        cin >> col1;
        if(col1>=n || col1<0){
            cout << endl << "not within valid bounds, try again: ";
        }
        else exit++;
    }
    cout << endl;
    cout << "Now enter the index for the other column: ";
    while(exit==1){
        cin>>col2;
        if(col2>=n || col2<0){
            cout << endl << "not within valid bounds, try again: ";
        }
        else exit++;
    }
    cout << endl;
    swap_cols(B, col1, col2, n);

    cout << "Now choose a matrix (A or B case sensitive): ";
    int row;
    int col;
    char m;
    exit=0;
    while(exit==0){
        cin >> m;
        if(m!='A' && m!='B'){
            cout << endl << "Input either A or B (It is case sensitive): ";
        }
        else exit++;
    }
    cout << endl;
    cout << "Now choose a row index: ";
    while(exit==1){
        cin >> row;
        if(row>=n || row<0){
            cout << endl << "not within valid bounds, try again: ";
        }
        else exit++;
    }
    cout << endl;
    cout << "Now choose a column index: ";
    while(exit==2){
        cin>>col;
        if(col>=n || col<0){
            cout << endl << "not within valid bounds, try again: ";
        }
        else exit++;
    }
    cout << endl;
    cout << "Now choose a new value (integer): ";
    int new_val = 0;
    cin>>new_val;
    cout << endl;
    cout << "Matrix " << m << " with updated element: " << endl;
    if(m=='A') swap_ele(A, row, col, new_val, n);
    else swap_ele(B, row, col, new_val, n);
    
    return 0;
}