# Refinery Production Optimization using Simplex Method

## 📋 Overview
This project implements the **Simplex Method** in C++ to solve a **Linear Programming (LP)** problem: determining the **optimal production mix** for a petroleum refinery producing gasoline and diesel under resource constraints.

**Background:**  
Initially developed as a team project for an Operations Research course, then significantly improved individually for clarity, robustness, and educational value.

---

## 🎯 Problem Statement

A petroleum refinery aims to maximize daily profit while operating under real-world resource constraints:

**Resources:**
- Crude oil supply: 15,000 barrels/day  
- Processing hours: 20,000 hours/day  

**Products:**

| Product  | Crude Oil (barrels) | Processing Time (hours) | Profit ($/barrel) |
|----------|---------------------|-------------------------|-------------------|
| Gasoline | 5                   | 4                       | $40               |
| Diesel   | 3                   | 10                      | $50               |

**Objective:**  
Determine optimal daily production quantities (x₁ = gasoline, x₂ = diesel) to maximize total profit without exceeding available resources.

---

## 💡 Solution Approach

1. **Mathematical Modeling:**  
   - Formulate the problem as a Linear Programming model
   - Objective function: Maximize Z = 40x₁ + 50x₂
   - Subject to resource constraints and non-negativity

2. **Simplex Algorithm:**  
   - Tableau-based iterative optimization
   - Pivot operations to move between feasible corner points
   - Terminates at optimal solution

3. **Validation:**  
   - ✅ Solved manually using pen and paper
   - ✅ Implemented in C++ from scratch
   - ✅ Results matched exactly (manual = computational)

---

## 📊 Results

**Optimal Solution:**
- **Maximum Profit:** $147368.42/day
- **Gasoline Production:** 2368.42 barrels/day
- **Diesel Production:** 1052.63 barrels/day
- **Iterations Required:** 2

---

## ✨ Key Features

- ✅ **Optimal Decision Making:** Quickly finds the best resource allocation
- ✅ **Scenario Analysis:** Test different resource availability and profit margins
- ✅ **Educational Tool:** Step-by-step Simplex implementation with clear comments
- ✅ **Production-Ready:** Comprehensive error handling and input validation
- ✅ **Validated Implementation:** Manual calculations confirm algorithm correctness

---

## 🛠️ Technologies

- **Language:** C++
- **Algorithm:** Simplex Method (Tableau-based)
- **Concepts:** Linear Programming, Operations Research, Optimization

---

## 🚀 How to Run

### Compilation:
```bash
g++ src/simplex.cpp -o simplex
```

### Execution:
```bash
./simplex
```

### Sample Input:
```
Number of constraints: 2
Number of variables: 2

Constraint 1: 5 3
Constraint 2: 4 10

RHS values: 15000 20000

Objective coefficients: 40 50
```

### Expected Output:
```
Maximum Profit: $147368.42

Decision Variables:
x1 = 2368.42  (Gasoline production)
x2 = 1052.63  (Diesel production)

```

---

## 🎓 Learning Outcomes

**Technical Skills:**
- Linear Programming formulation
- Simplex Algorithm implementation
- C++ programming best practices
- Algorithm validation techniques

**Problem-Solving:**
- Breaking down complex optimization problems
- Translating business requirements into mathematical models
- Manual vs. computational problem-solving

---

## 🤝 Contributing

Feedback and suggestions are welcome! Feel free to:
- Open an issue for bugs or feature requests
- Submit pull requests for improvements
- Use this as a learning resource

---

## 📧 Contact

For questions or collaboration:
- LinkedIn: [www.linkedin.com/in/mosab-anwar-66b189319]

---