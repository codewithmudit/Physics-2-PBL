# ☀️ Solar Cell I-V Characteristics Analyzer

A C++ console-based application that analyzes the **Current-Voltage (I-V) characteristics of a Solar Cell**. The program allows users to input experimental observations, calculate important solar cell parameters, and visualize I-V and P-V curves directly in the terminal.

This project was developed as part of the **Physics-II Project Based Learning (PBL)** on the topic **"I-V Characteristics of Solar Cell"** at Jaypee Institute of Information Technology. :contentReference[oaicite:0]{index=0}

---

## 📌 Features

- Input experimental voltage and current observations
- Automatic power calculation
- Determine key solar cell parameters:
  - Open Circuit Voltage (**Voc**)
  - Short Circuit Current (**Isc**)
  - Maximum Power Point (**MPP**)
  - Voltage at MPP (**Vmp**)
  - Current at MPP (**Imp**)
  - Fill Factor (**FF**)
  - Efficiency (**η**)
- Generate terminal-based:
  - I-V Characteristic Curve
  - P-V Characteristic Curve
- Interactive menu-driven interface

---

## 🧮 Parameters Calculated

### Open Circuit Voltage (Voc)
The maximum voltage produced by the solar cell when no current flows.

### Short Circuit Current (Isc)
The current produced when the output terminals are shorted.

### Maximum Power Point (MPP)
The operating point where the solar cell delivers maximum power.

### Fill Factor (FF)

\[
FF = \frac{V_{mp} \times I_{mp}}{V_{oc} \times I_{sc}}
\]

### Efficiency (η)

\[
\eta = \frac{P_{max}}{P_{incident}} \times 100
\]

---

## 🛠️ Technologies Used

- C++
- Object-Oriented Programming (OOP)
- STL Containers (`vector`)
- Mathematical Computations
- Terminal-based Graph Plotting

---

## 📂 Project Structure

```
Solar-Cell-IV-Analyzer/
│
├── main.cpp
├── README.md
└── sample_output/
```

---

## 🚀 How to Run

### Compile

```bash
g++ main.cpp -o solar_cell
```

### Execute

```bash
./solar_cell
```

---

## 📋 Sample Menu

```text
============================================
     SOLAR CELL I-V CHARACTERISTICS ANALYZER
============================================
1. Input Observations
2. View Calculations
3. Display Key Parameters
4. Plot I-V Curve
5. Plot P-V Curve
6. Exit
============================================
```

---

## 📊 Sample Input

```text
Voltage (V)    Current (mA)

0.00           20.0
0.10           18.5
0.20           16.0
0.30           13.5
0.40           10.0
0.50           6.5
0.60           3.0
0.65           0.0
```

---

## 📈 Example Output

```text
Open Circuit Voltage (Voc): 0.6500 V
Short Circuit Current (Isc): 20.0000 mA
Voltage at MPP (Vmp): 0.3000 V
Current at MPP (Imp): 13.5000 mA
Maximum Power (Pmax): 4.0500 mW
Fill Factor: 0.3115
Efficiency: 0.4050%
```

---

## 🎯 Learning Outcomes

This project demonstrates:

- Solar cell performance analysis
- Experimental data processing
- Application of photovoltaic concepts
- OOP implementation in C++
- Data visualization using terminal graphics

---

## 🔮 Future Improvements

- Export results to CSV files
- Graph plotting using external libraries
- GUI version using Qt or Tkinter
- Real-time sensor integration
- More accurate efficiency calculations
- Support for multiple solar cell datasets

---

## 👨‍💻 Authors

**Mudit Singh**  
Jaypee Institute of Information Technology

**Moksh Khatri**  
Jaypee Institute of Information Technology

---

## 📜 License

This project is developed for educational and academic purposes. Feel free to use and modify it for learning.
