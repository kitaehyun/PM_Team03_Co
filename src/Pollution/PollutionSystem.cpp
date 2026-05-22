#include "PollutionSystem.hpp"

PollutionSystem::PollutionSystem():soilPollutionManager(SoilPollutionManager()), waterPollution(WaterPollution()), airPollution(AirPollution()) {}

double PollutionSystem::getGeneralPollutionValue() const {
    double sp_pval = soilPollutionManager.meanSoilPollutionValue();
    int wp_pval = waterPollution.getPollution();
    int ap_pval = airPollution.getPollution();

    return 0.4*sp_pval + 0.4*ap_pval + 0.2*wp_pval;
} 

void PollutionSystem::dailyUpdate() {
    double generalPval = getGeneralPollutionValue();

    soilPollutionManager.setPollutionRate((int)floor(generalPval*0.04));
    waterPollution.setPollutionRate((int)floor(generalPval*0.02));
    airPollution.setPollutionRate((int)floor(generalPval*0.04));

    Pollution p = waterPollution.getPollution();
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> xDis(0, 100); // 100 should be replaced with max x-coord.
    std::uniform_int_distribution<int> yDis(0, 100); // 100 should be replaced with max y-coord.
    int x = xDis(gen);
    int y = yDis(gen);
    SoilPollution* sp = soilPollutionManager.findByPosition(x, y);
    int cnt(0);
    while(sp == nullptr) {
        x = xDis(gen);
        y = yDis(gen);
        sp = soilPollutionManager.findByPosition(x, y);
        if(++cnt == 100) break;
    }

    if(sp != nullptr) {
        switch (p.stage()) {
            case Clean:
            case Normal:
                break;
            case Extreme:
                sp->pollute(3);
                break;
            case Insane:
                sp->pollute(4);
                break;
            case Torment:
                sp->pollute(7);
                break;
            default:
                break;
        }
    }
    

    soilPollutionManager.dailyUpdate();
    waterPollution.dailyUpdate();
    airPollution.dailyUpdate();
}