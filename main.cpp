#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include <string>

using namespace std;

class SolarCell {
private:
    vector<double> voltage;
    vector<double> current;
    vector<double> power;
    
public:
    // Input observations
    void inputObservations() {
        int n;
        cout << "\n========== SOLAR CELL I-V CHARACTERISTICS ==========\n";
        cout << "Enter number of observations: ";
        cin >> n;
        
        if (n <= 0) {
            cout << "Invalid number of observations!\n";
            return;
        }
        
        voltage.clear();
        current.clear();
        power.clear();
        
        cout << "\nEnter Voltage (V) and Current (mA) for each observation:\n";
        cout << "---------------------------------------------------\n";
        
        for (int i = 0; i < n; i++) {
            double v, i_val;
            cout << "Observation " << (i + 1) << ":\n";
            cout << "  Voltage (V): ";
            cin >> v;
            cout << "  Current (mA): ";
            cin >> i_val;
            
            voltage.push_back(v);
            current.push_back(i_val);
            power.push_back(v * i_val); // Power in mW
        }
    }
    
    // Calculate results
    void calculateResults() {
        cout << "\n========== CALCULATIONS ==========\n";
        cout << fixed << setprecision(4);
        
        cout << "\nVoltage (V)\t| Current (mA)\t| Power (mW)\n";
        cout << "--------------------------------------------\n";
        
        for (size_t i = 0; i < voltage.size(); i++) {
            cout << voltage[i] << "\t\t| " << current[i] << "\t\t| " << power[i] << "\n";
        }
    }
    
    // Display key parameters
    void displayParameters() {
        if (voltage.empty()) {
            cout << "No data to display!\n";
            return;
        }
        
        cout << "\n========== KEY PARAMETERS ==========\n";
        cout << fixed << setprecision(4);
        
        // Open Circuit Voltage (Voc) - voltage when current is minimum
        double voc = voltage[0];
        double isc = current[0];
        
        for (size_t i = 0; i < voltage.size(); i++) {
            if (current[i] < isc) isc = current[i];
        }
        
        // Maximum Power Point
        int maxPowerIdx = 0;
        double maxPower = power[0];
        for (size_t i = 1; i < power.size(); i++) {
            if (power[i] > maxPower) {
                maxPower = power[i];
                maxPowerIdx = i ;
            }
        }
        
        double vmp = voltage[maxPowerIdx];
        double imp = current[maxPowerIdx];
        
        // Find Voc more accurately (extrapolate where current becomes 0)
        for (size_t i = 0; i < voltage.size(); i++) {
            if (current[i] < 0.1) voc = voltage[i];
        }
        
        // Find Isc more accurately (extrapolate where voltage becomes 0)
        for (size_t i = 0; i < voltage.size(); i++) {
            if (voltage[i] < 0.1) isc = current[i];
        }
        if (isc == 0) isc = current[0];
        
        // Fill Factor
        double fillFactor = (vmp * imp) / (voc * isc);
        
        // Efficiency (assuming incident power of 100 mW/cm² and cell area)
        double incidentPower = 1000.0; // mW (1000 mW/cm² standard test condition)
        double efficiency = (maxPower / incidentPower) * 100.0;
        
        cout << "Open Circuit Voltage (Voc): " << voc << " V\n";
        cout << "Short Circuit Current (Isc): " << isc << " mA\n";
        cout << "Voltage at MPP (Vmp): " << vmp << " V\n";
        cout << "Current at MPP (Imp): " << imp << " mA\n";
        cout << "Maximum Power (Pmax): " << maxPower << " mW\n";
        cout << "Fill Factor: " << fillFactor << " (" << (fillFactor * 100) << "%)\n";
        cout << "Efficiency: " << efficiency << "%\n";
    }
    
    // Plot I-V Curve in terminal
    void plotIVCurve() {
        if (voltage.empty()) {
            cout << "No data to plot!\n";
            return;
        }
        
        cout << "\n========== I-V CHARACTERISTIC CURVE ==========\n";
        
        // Find min and max for scaling
        double maxCurrent = *max_element(current.begin(), current.end());
        double minCurrent = *min_element(current.begin(), current.end());
        double maxVoltage = *max_element(voltage.begin(), voltage.end());
        
        int plotHeight = 20;
        int plotWidth = 60;
        
        // Create plot
        vector<vector<char>> plot(plotHeight + 1, vector<char>(plotWidth + 1, ' '));
        
        // Draw axes
        for (int i = 0; i <= plotHeight; i++) {
            plot[i][0] = '|';
        }
        for (int j = 0; j <= plotWidth; j++) {
            plot[plotHeight][j] = '-';
        }
        plot[plotHeight][0] = '+';
        
        // Plot points
        for (size_t i = 0; i < voltage.size(); i++) {
            int x = (int)((voltage[i] / maxVoltage) * plotWidth);
            int y = plotHeight - (int)(((current[i] - minCurrent) / (maxCurrent - minCurrent)) * plotHeight);
            
            if (x >= 0 && x <= plotWidth && y >= 0 && y <= plotHeight) {
                plot[y][x] = '*';
            }
        }
        
        // Print plot
        for (int i = 0; i <= plotHeight; i++) {
            for (int j = 0; j <= plotWidth; j++) {
                cout << plot[i][j];
            }
            if (i == 0) cout << " Current (mA)";
            if (i == plotHeight) cout << " Voltage (V)";
            cout << "\n";
        }
    }
    
    // Plot P-V Curve in terminal
    void plotPVCurve() {
        if (voltage.empty()) {
            cout << "No data to plot!\n";
            return;
        }
        
        cout << "\n========== P-V CHARACTERISTIC CURVE ==========\n";
        
        // Find min and max for scaling
        double maxPower = *max_element(power.begin(), power.end());
        double minPower = *min_element(power.begin(), power.end());
        double maxVoltage = *max_element(voltage.begin(), voltage.end());
        
        int plotHeight = 20;
        int plotWidth = 60;
        
        // Create plot
        vector<vector<char>> plot(plotHeight + 1, vector<char>(plotWidth + 1, ' '));
        
        // Draw axes
        for (int i = 0; i <= plotHeight; i++) {
            plot[i][0] = '|';
        }
        for (int j = 0; j <= plotWidth; j++) {
            plot[plotHeight][j] = '-';
        }
        plot[plotHeight][0] = '+';
        
        // Plot points
        for (size_t i = 0; i < voltage.size(); i++) {
            int x = (int)((voltage[i] / maxVoltage) * plotWidth);
            int y = plotHeight - (int)(((power[i] - minPower) / (maxPower - minPower)) * plotHeight);
            
            if (x >= 0 && x <= plotWidth && y >= 0 && y <= plotHeight) {
                plot[y][x] = '*';
            }
        }
        
        // Print plot
        for (int i = 0; i <= plotHeight; i++) {
            for (int j = 0; j <= plotWidth; j++) {
                cout << plot[i][j];
            }
            if (i == 0) cout << " Power (mW)";
            if (i == plotHeight) cout << " Voltage (V)";
            cout << "\n";
        }
    }
    
    // Main menu
    void run() {
        int choice;
        
        while (true) {
            cout << "\n============================================\n";
            cout << "     SOLAR CELL I-V CHARACTERISTICS ANALYZER\n";
            cout << "============================================\n";
            cout << "1. Input Observations\n";
            cout << "2. View Calculations\n";
            cout << "3. Display Key Parameters\n";
            cout << "4. Plot I-V Curve\n";
            cout << "5. Plot P-V Curve\n";
            cout << "6. Exit\n";
            cout << "============================================\n";
            cout << "Enter your choice: ";
            cin >> choice;
            
            switch (choice) {
                case 1:
                    inputObservations();
                    break;
                case 2:
                    calculateResults();
                    break;
                case 3:
                    displayParameters();
                    break;
                case 4:
                    plotIVCurve();
                    break;
                case 5:
                    plotPVCurve();
                    break;
                case 6:
                    cout << "\nThank you for using Solar Cell Analyzer!\n";
                    return;
                default:
                    cout << "Invalid choice! Please try again.\n";
            }
        }
    }
};

int main() {
    SolarCell solarCell;
    solarCell.run();
    return 0;
}
