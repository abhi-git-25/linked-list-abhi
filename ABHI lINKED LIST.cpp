#include <iostream>
#include <iomanip>   // for setw
#include <limits>  
using namespace std;

// Node representing a single non-zero entry in the sparse structure
struct SparseEntry {
    int r_idx;
    int c_idx;
    int value;
    SparseEntry* nextPtr;

    SparseEntry(int r, int c, int v) : r_idx(r), c_idx(c), value(v), nextPtr(nullptr) {}
};

// Manager class — stores non-zero entries as a singly-linked list
class LinkedSparseMatrix {
private:
    SparseEntry* linkList1_head; 
    SparseEntry* linkList1_tail; 

public:
    LinkedSparseMatrix() {
        linkList1_head = new SparseEntry(-1, -1, 0); 
        linkList1_tail = linkList1_head;
    }

    ~LinkedSparseMatrix() {
        SparseEntry* walker = linkList1_head;
        while (walker) {
            SparseEntry* nextNode = walker->nextPtr;
            delete walker;
            walker = nextNode;
        }
    }

    
    void appendCell(int rr, int cc, int vv) {
        if (vv == 0) return; // skip zero values
        SparseEntry* newNode = new SparseEntry(rr, cc, vv);
        linkList1_tail->nextPtr = newNode;
        linkList1_tail = newNode;
    }

    
    void printChain() const {
        const SparseEntry* cursor = linkList1_head->nextPtr; 
        if (!cursor) {
            cout << "Matrix contains no stored (non-zero) cells.\n";
            return;
        }

        cout << "\n-- Non-zero cell chain (sparse) --\n";
        cout << left << setw(8) << "Index" << setw(10) << "Row" << setw(12) << "Col"
             << setw(12) << "Value" << "NextPtr\n";
        cout << "----\n";

        int linkList2_counter = 0;
        while (cursor != nullptr) {
            cout << setw(8) << linkList2_counter
                 << setw(10) << cursor->r_idx
                 << setw(12) << cursor->c_idx
                 << setw(12) << cursor->value
                 << cursor->nextPtr
                 << '\n';
            cursor = cursor->nextPtr;
            ++linkList2_counter;
        }
        cout << "------\n";
    }
};

int main() {
    LinkedSparseMatrix linkListMatrix;

    int numRows_L1 = 0;
    int numCols_L1 = 0;

    cout << "Specify matrix size.\n";
    cout << "Number of rows > ";
    if (!(cin >> numRows_L1)) {
        cerr << "Invalid input for rows. Exiting.\n";
        return 1;
    }
    cout << "Number of columns > ";
    if (!(cin >> numCols_L1)) {
        cerr << "Invalid input for columns. Exiting.\n";
        return 1;
    }

    cout << "\nEnter values cell-by-cell. Zeros will not be stored.\n\n";

    
    int r = 0;
    do {
        for (int c = 0; c < numCols_L1; ++c) {
            int cellVal = 0;
            bool gotVal = false;

            // Repeatedly prompt until a valid integer is entered
            while (!gotVal) {
                cout << "Cell [" << r << "," << c << "] value: ";
                if (cin >> cellVal) {
                    gotVal = true;
                } else {
                    // clear error and ignore the rest of the line
                    cin.clear();
                    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    cout << "Invalid integer — please re-enter.\n";
                }
            }

            linkListMatrix.appendCell(r, c, cellVal);
        }
        ++r;
    } while (r < numRows_L1);

    int linkList3_summary = 0;
    for (int ii = 0; ii < 1; ++ii) {
        cout << "\nInput capture complete for " << numRows_L1 << " rows and " << numCols_L1 << " columns.\n";
        ++linkList3_summary;
    }

    linkListMatrix.printChain();

    return 0;
}
