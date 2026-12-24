#pragma once
#include <string>

struct AircraftData {
    std::wstring modelName;      
    int aircraftType;            
    double wingspan;             
    double length;               
    double mass;                 
    double maxSpeed;            
    std::wstring construction;   
};

bool ValidateAircraftInput(
    const std::wstring& modelName,
    int aircraftType,
    const std::wstring& wingspanStr,
    const std::wstring& lengthStr,
    const std::wstring& massStr,
    const std::wstring& speedStr,
    const std::wstring& construction,
    AircraftData& outData,
    std::wstring& outErrorMessage
);

bool SaveAircraftToFile(const std::wstring& filePath, const AircraftData& data, std::wstring& outError);
bool LoadAircraftFromFile(const std::wstring& filePath, AircraftData& outData, std::wstring& outError);
double CalculateWingLoading(const AircraftData& data);