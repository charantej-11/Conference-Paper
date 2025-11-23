#include <stdio.h>
#include <math.h>

#define NUM_SCENARIOS 3

typedef struct {
    char  name[32];
    double power_W;        // Average power consumption (W)
    double throughput_Gbps;
    double latency_ms;
} Scenario;

// Carbon intensity: kg CO2 per kWh (example value)
const double CARBON_INTENSITY = 0.40; 

// Convert Watts to kWh for 1 hour
double power_to_kWh(double power_W) {
    return power_W / 1000.0;  // W * 1h / 1000 = kWh
}

// Energy efficiency: Gbps per Watt
double energy_efficiency(double throughput_Gbps, double power_W) {
    if (power_W == 0) return 0.0;
    return throughput_Gbps / power_W;
}

// Carbon emission in kg CO2 per hour
double carbon_emission(double power_W) {
    double energy_kWh = power_to_kWh(power_W);
    return energy_kWh * CARBON_INTENSITY;
}

int main(void) {
    Scenario scenarios[NUM_SCENARIOS] = {
        {"Baseline_6G",       1480.0, 102.0, 0.45},
        {"Hybrid",            1015.0,  87.0, 0.67},
        {"Hybrid_IRS_AI",      620.0,  94.0, 0.51}
    };

    printf("Green 6G Scenario Comparison\n");
    printf("---------------------------------------------------------------\n");
    printf("%-15s %-10s %-10s %-10s %-12s %-10s\n",
           "Scenario", "Power(W)", "Thr(Gbps)", "Lat(ms)",
           "EE(Gbps/W)", "CO2(kg/h)");
    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < NUM_SCENARIOS; i++) {
        double ee   = energy_efficiency(scenarios[i].throughput_Gbps,
                                        scenarios[i].power_W);
        double co2  = carbon_emission(scenarios[i].power_W);

        printf("%-15s %-10.1f %-10.1f %-10.2f %-12.4f %-10.3f\n",
               scenarios[i].name,
               scenarios[i].power_W,
               scenarios[i].throughput_Gbps,
               scenarios[i].latency_ms,
               ee,
               co2);
    }

    printf("---------------------------------------------------------------\n");
    return 0;
}
