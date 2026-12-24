#include "AircraftLogic.h"
#include <fstream>
#include <sstream>
#include <cwchar>

static std::wstring Trim(const std::wstring& str) {
    size_t first = str.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos) return L"";
    size_t last = str.find_last_not_of(L" \t\r\n");
    return str.substr(first, last - first + 1);
}

static bool ParsePositiveDouble(const std::wstring& input, double& result) {
    std::wstring cleaned = Trim(input);
    if (cleaned.empty()) return false;

    for (wchar_t& ch : cleaned) {
        if (ch == L',') ch = L'.';
    }

    try {
        size_t idx = 0;
        result = std::stod(cleaned, &idx);
        if (idx != cleaned.length()) return false;
        return result > 0.0;
    }
    catch (...) {
        return false;
    }
}

bool ValidateAircraftInput(
    const std::wstring& modelName,
    int aircraftType,
    const std::wstring& wingspanStr,
    const std::wstring& lengthStr,
    const std::wstring& massStr,
    const std::wstring& speedStr,
    const std::wstring& construction,
    AircraftData& outData,
    std::wstring& outErrorMessage)
{
    std::wstring cleanName = Trim(modelName);
    if (cleanName.empty()) {
        outErrorMessage = L"Введіть назву або модель літального апарату.";
        return false;
    }

    if (aircraftType < 0 || aircraftType > 2) {
        outErrorMessage = L"Оберіть коректний тип літального апарату.";
        return false;
    }

    double wingspan = 0.0, length = 0.0, mass = 0.0, speed = 0.0;

    if (!ParsePositiveDouble(wingspanStr, wingspan) || wingspan > 150.0) {
        outErrorMessage = L"Розмах крила або діаметр гвинта має бути числом від 0.1 до 150 м.";
        return false;
    }

    if (!ParsePositiveDouble(lengthStr, length) || length > 150.0) {
        outErrorMessage = L"Довжина фюзеляжу має бути числом від 0.1 до 150 м.";
        return false;
    }

    if (!ParsePositiveDouble(massStr, mass) || mass > 1000000.0) {
        outErrorMessage = L"Злітна маса має бути додатним числом (до 1 000 000 кг).";
        return false;
    }

    if (!ParsePositiveDouble(speedStr, speed) || speed > 5000.0) {
        outErrorMessage = L"Максимальна швидкість має бути числом від 1 до 5000 км/год.";
        return false;
    }

    std::wstring cleanConstr = Trim(construction);
    if (cleanConstr.empty()) {
        outErrorMessage = L"Вкажіть опис конструкції літального апарату.";
        return false;
    }

    outData.modelName = cleanName;
    outData.aircraftType = aircraftType;
    outData.wingspan = wingspan;
    outData.length = length;
    outData.mass = mass;
    outData.maxSpeed = speed;
    outData.construction = cleanConstr;
    return true;
}

bool SaveAircraftToFile(const std::wstring& filePath, const AircraftData& data, std::wstring& outError) {
    FILE* file = nullptr;
    if (_wfopen_s(&file, filePath.c_str(), L"wt, ccs=UTF-8") != 0 || !file) {
        outError = L"Не вдалося відкрити файл для запису.";
        return false;
    }

    fwprintf(file, L"MODEL=%ls\n", data.modelName.c_str());
    fwprintf(file, L"TYPE=%d\n", data.aircraftType);
    fwprintf(file, L"WINGSPAN=%.2f\n", data.wingspan);
    fwprintf(file, L"LENGTH=%.2f\n", data.length);
    fwprintf(file, L"MASS=%.2f\n", data.mass);
    fwprintf(file, L"SPEED=%.2f\n", data.maxSpeed);
    fwprintf(file, L"CONSTRUCTION=%ls\n", data.construction.c_str());

    fclose(file);
    return true;
}

bool LoadAircraftFromFile(const std::wstring& filePath, AircraftData& outData, std::wstring& outError) {
    FILE* file = nullptr;
    if (_wfopen_s(&file, filePath.c_str(), L"rt, ccs=UTF-8") != 0 || !file) {
        outError = L"Не вдалося відкрити обраний файл для читання.";
        return false;
    }

    wchar_t buffer[1024];
    std::wstring model, typeStr, wingspanStr, lengthStr, massStr, speedStr, constr;

    while (fgetws(buffer, 1024, file)) {
        std::wstring line = Trim(buffer);
        size_t eqPos = line.find(L'=');
        if (eqPos == std::wstring::npos) continue;

        std::wstring key = line.substr(0, eqPos);
        std::wstring val = line.substr(eqPos + 1);

        if (key == L"MODEL") model = val;
        else if (key == L"TYPE") typeStr = val;
        else if (key == L"WINGSPAN") wingspanStr = val;
        else if (key == L"LENGTH") lengthStr = val;
        else if (key == L"MASS") massStr = val;
        else if (key == L"SPEED") speedStr = val;
        else if (key == L"CONSTRUCTION") constr = val;
    }
    fclose(file);

    int typeVal = -1;
    try {
        typeVal = std::stoi(Trim(typeStr));
    }
    catch (...) {
        outError = L"Файл пошкоджено або він має некоректний формат поля TYPE.";
        return false;
    }

    return ValidateAircraftInput(
        model, typeVal, wingspanStr, lengthStr, massStr, speedStr, constr, outData, outError
    );
}

double CalculateWingLoading(const AircraftData& data) {
    if (data.wingspan <= 0.0) return 0.0;
    return data.mass / data.wingspan;
}