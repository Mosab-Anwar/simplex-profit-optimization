/*
 * ========================================================
 * SIMPLEX METHOD IMPLEMENTATION
 * Project: Oil Refinery Production Optimization
 * Course: Operations Research
 * ========================================================
 * Description: Solves Linear Programming maximization 
 * problems using the Simplex Algorithm
 * ========================================================
 */

#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

// for maximum size
const int MAX_CONSTRAINTS = 50;
const int MAX_VARIABLES = 50;

// Display the current tableau (optional - for learning)
void displayTableau(double table[][MAX_VARIABLES], int rows, int cols) {
    cout << "\n--- Current Tableau ---\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            // This makes the output clean and easy to read
            // Format: 10-char width, 2 decimals, no scientific result
            cout << setw(10) << fixed << setprecision(2) << table[i][j] << " ";
        cout << endl;
    }
    cout << "----------------------\n";
}

int main() {
    int m, n;
    
    // ===== STEP 1: INPUT PROBLEM DIMENSIONS =====
    cout << "========================================\n";
    cout << "  SIMPLEX METHOD - LP SOLVER\n";
    cout << "========================================\n\n";
    
    cout << "Enter number of constraints: ";
    cin >> m;
    cout << "Enter number of decision variables: ";
    cin >> n;
    
    // Input validation
    if (m <= 0 || n <= 0 || m > MAX_CONSTRAINTS || n > MAX_VARIABLES) {
        cout << "\nERROR: Invalid input! Please enter positive values.\n";
        cout << "Maximum constraints: " << MAX_CONSTRAINTS << "\n";
        cout << "Maximum variables: " << MAX_VARIABLES << "\n";
        return 1;
    }

    int rows = m + 1;  // m constraints + 1 objective function row
    int cols = n + m + 1;  // n variables + m slack variables + 1 RHS/solution

    double table[MAX_CONSTRAINTS][MAX_VARIABLES];
    
    // Initialize tableau with zeros
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            table[i][j] = 0;

    // ===== STEP 2: INPUT CONSTRAINT COEFFICIENTS =====
    cout << "\n--- Enter Constraint Coefficients ---\n";
    cout << "(Enter row by row, " << n << " values per constraint)\n\n";
    
    for (int i = 0; i < m; i++) {
        cout << "Constraint " << (i + 1) << ": ";
        for (int j = 0; j < n; j++) {
            cin >> table[i][j];
        }
    }

    // ===== STEP 3: ADD SLACK VARIABLES =====
    for (int i = 0; i < m; i++)
        table[i][n + i] = 1;

    // ===== STEP 4: INPUT (RHS) VALUES =====
    cout << "\n--- Enter RHS Values (Resource Limits) ---\n";
    for (int i = 0; i < m; i++) {
        cout << "RHS for constraint " << (i + 1) << ": ";
        cin >> table[i][cols - 1];
        
        // Validate non-negative RHS
        if (table[i][cols - 1] < 0) {
            cout << "WARNING: Negative RHS detected. Solution may be infeasible.\n";
        }
    }

    // ===== STEP 5: INPUT OBJECTIVE FUNCTION COEFFICIENTS =====
    cout << "\n--- Enter Objective Function Coefficients ---\n";
    cout << "(Profit/cost per unit for each variable)\n";
    for (int j = 0; j < n; j++) {
        cout << "Coefficient for x" << (j + 1) << ": ";
        cin >> table[m][j];
        table[m][j] *= -1;   // Negate for maximization (Simplex standard form)
    }
    
    // ===== STEP 6: SIMPLEX ALGORITHM - MAIN LOOP =====
    // This is the core optimization engine - iteratively improves the solution
    // until we find the maximum profit
    
        cout << "\n========================================\n";
        cout << "  SOLVING USING SIMPLEX ALGORITHM...\n";
        cout << "========================================\n";
  
        int iteration = 0;
    const int MAX_ITERATIONS = 100;  // Safety limit to prevent infinite loops
    
    while (iteration < MAX_ITERATIONS) {
        iteration++;
        
        // STEP 6a: Find entering variable (most negative in objective row)
        // Pick the most negative coefficient → highest profit improvement
        int pivotCol = -1;
        double minVal = 0;

        for (int j = 0; j < cols - 1; j++) {
            if (table[m][j] < minVal) {
                minVal = table[m][j];
                pivotCol = j;  // This variable will enter the basis (increase from 0)
            }
        }

        // Check for optimality
        // Job: If no negative coefficients remain, we've maximized profit!
        if (pivotCol == -1) {
            cout << "\nOptimal solution found after " << iteration - 1 << " iterations!\n";
            break;
        }

        // STEP 6b: Find leaving variable (minimum ratio test)
        // Job: Determine which constraint becomes binding (which resource runs out first)
        int pivotRow = -1;       // -1 means "no row selected yet" (valid rows are 0, 1, 2...)
        double minRatio = 1e9;  // Start with a very large number

        for (int i = 0; i < m; i++) {
            if (table[i][pivotCol] > 1e-6) {  
                // 1e-6 = 0.000001 (threshold for considering value as non-zero)
                // Only consider positive coefficients (avoid division by zero)
                double ratio = table[i][cols - 1] / table[i][pivotCol];
                if (ratio >= 0 && ratio < minRatio) {
                    minRatio = ratio;
                    pivotRow = i;  // This constraint will become binding/equal (slack becomes 0)
                }
            }
        }

        // Check for unbounded solution
        // Job: If no valid pivot row found, profit can increase infinitely (problem formulation error)
        if (pivotRow == -1) {
            cout << "\nERROR: Unbounded solution detected!\n";
            cout << "The problem has no finite optimal solution.\n";
            return 1;
        }

        // STEP 6c: Perform pivot operation
        // Job: Transform the tableau to move to a better solution (corner point of feasible region)
        double pivot = table[pivotRow][pivotCol];
        
        // Normalize pivot row (make pivot element = 1)
        for (int j = 0; j < cols; j++)
            table[pivotRow][j] /= pivot;

        // Eliminate pivot column in other rows (make them all zero except pivot row)
        // Job: Update all other constraints to reflect the new basic solution
        for (int i = 0; i < rows; i++) {
            if (i != pivotRow) {
                double factor = table[i][pivotCol];
                for (int j = 0; j < cols; j++)
                    table[i][j] -= factor * table[pivotRow][j];
            }
        }
    }
    
    if (iteration >= MAX_ITERATIONS) {
        cout << "\nWARNING: Maximum iterations reached. Solution may not be optimal.\n";
    }

    // ===== STEP 7: EXTRACT AND DISPLAY SOLUTION =====
    cout << "\n========================================\n";
    cout << "  OPTIMAL SOLUTION\n";
    cout << "========================================\n";
    
    // Set format for all following outputs: normal numbers with 2 decimals
    cout << fixed << setprecision(2);
    cout << "\nMaximum Profit/Objective Value: $" << table[m][cols - 1] << "\n\n";

    cout << "Decision Variables:\n";
    cout << "-------------------\n";
    
    for (int j = 0; j < n; j++) {
        double value = 0;
        bool isBasic = true;
        int rowIndex = -1;

        // Check if variable is basic (appears in basis with coefficient = 1 in exactly one row)
        // Job: Extract the solution values for decision variables from the final tableau
        for (int i = 0; i < m; i++) {
            if (fabs(table[i][j] - 1.0) < 1e-6 && rowIndex == -1) {
                rowIndex = i;
            } else if (fabs(table[i][j]) > 1e-6) {
                isBasic = false;
            }
        }

        if (isBasic && rowIndex != -1)
            value = table[rowIndex][cols - 1];

        cout << "x" << (j + 1) << " = " << value;
        
        // Add interpretation for refinery problem
        if (j == 0) cout << "  (Gasoline production)";
        if (j == 1) cout << "  (Diesel production)";
        cout << endl;
    }

    cout << "\n========================================\n";
    cout << "Thank you for using Simplex Solver!\n";
    cout << "========================================\n";

    return 0;
}