#pragma once
// ============================================================================
// ВАРИАНТ 36: Система расчёта временных параметров транспортных маршрутов
// ============================================================================

#include <string>
#include <cmath>
#include <sstream>
#include <iomanip>
#include "../../json.hpp"

namespace TaskVariant {

    struct Input {
        double distance = 0.0;          // расстояние
        double speed = 0.0;             // скорость
        std::string distance_unit = "km"; // "km" | "miles"
        std::string speed_unit = "km/h";  // "km/h" | "m/s" | "mph"
    };

    struct Output {
        std::string time_str;           // "Время: Xч Yм"
        std::string avg_speed_str;      // "Средняя скорость: Z.zz км/ч"
        std::string hours_str;          // "Затраты: W.ww ч"
    };

    // ---------- Валидация ----------
    inline std::string validate(const Input& in) {
        if (in.distance < 0.1 || in.distance > 100000.0)
            return "distance must be in [0.1, 100000]";
        if (in.speed < 1.0 || in.speed > 500.0)
            return "speed must be in [1, 500]";
        if (in.distance_unit != "km" && in.distance_unit != "miles")
            return "distance_unit must be \"km\" or \"miles\"";
        if (in.speed_unit != "km/h" && in.speed_unit != "m/s" && in.speed_unit != "mph")
            return "speed_unit must be \"km/h\", \"m/s\" or \"mph\"";
        return "";
    }

    // ---------- Расчёт ----------
    inline Output calculate(const Input& in) {
        // Конвертация в км и км/ч
        double dist_km = in.distance;
        if (in.distance_unit == "miles")
            dist_km *= 1.60934;

        double speed_kmh = in.speed;
        if (in.speed_unit == "m/s")
            speed_kmh *= 3.6;
        else if (in.speed_unit == "mph")
            speed_kmh *= 1.60934;

        double time_h = dist_km / speed_kmh;

        int hours = static_cast<int>(time_h);
        int minutes = static_cast<int>(std::round((time_h - hours) * 60.0));
        if (minutes == 60) { hours++; minutes = 0; }

        // Форматирование
        std::ostringstream t, s, h;
        t << "Время: " << hours << "ч " << minutes << "м";
        s << "Средняя скорость: " << std::fixed << std::setprecision(2) << speed_kmh << " км/ч";
        h << "Затраты: " << std::fixed << std::setprecision(2) << time_h << " ч";

        Output out;
        out.time_str = t.str();
        out.avg_speed_str = s.str();
        out.hours_str = h.str();
        return out;
    }

    // ---------- Парсинг JSON ----------
    inline Input parse(const std::string& body) {
        Input in{};

        auto get_d = [&](const std::string& key) -> double {
            auto p = body.find("\"" + key + "\"");
            if (p == std::string::npos) return 0.0;
            p = body.find(':', p);
            if (p == std::string::npos) return 0.0;
            try { return std::stod(body.substr(p + 1)); }
            catch (...) { return 0.0; }
        };

        auto get_s = [&](const std::string& key) -> std::string {
            auto p = body.find("\"" + key + "\"");
            if (p == std::string::npos) return "";
            p = body.find(':', p);
            if (p == std::string::npos) return "";
            p = body.find('"', p + 1);
            if (p == std::string::npos) return "";
            auto end = body.find('"', p + 1);
            if (end == std::string::npos) return "";
            return body.substr(p + 1, end - p - 1);
        };

        in.distance = get_d("distance");
        in.speed = get_d("speed");

        std::string du = get_s("distance_unit");
        if (!du.empty()) in.distance_unit = du;

        std::string su = get_s("speed_unit");
        if (!su.empty()) in.speed_unit = su;

        return in;
    }

    // ---------- JSON-ответ ----------
    inline std::string to_json(const Output& out) {
        JObj o;
        o.str("time", out.time_str);
        o.str("avg_speed", out.avg_speed_str);
        o.str("hours", out.hours_str);
        return o.str();
    }

} // namespace TaskVariant