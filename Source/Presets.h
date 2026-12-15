#pragma once
#include <vector>

// Any parameter not listed in a preset is reset to its default.
// n1Type / n2Type index the 100-entry table in NoiseBank.h.
struct PV { const char* id; float v; };
struct Preset { const char* name; std::vector<PV> vals; };

inline const std::vector<Preset>& presets()
{
    static const std::vector<Preset> all = {
        {"Init", {}},
        {"Warm Tape", {{"wobDepth",.35f},{"wobFlutter",.4f},{"drive",8},{"tone",6500},{"nHiss",.35f},{"n1Level",0}}},
        {"Dusty Vinyl", {{"wobDepth",.15f},{"drive",5},{"tone",7000},{"n1Type",52},{"n1Level",.6f}}},
        {"Old Shellac 78", {{"wobDepth",.25f},{"wobFlutter",.5f},{"drive",10},{"tone",3500},{"bits",12},{"n1Type",57},{"n1Level",.7f},{"n2Type",56},{"n2Level",.4f},{"noiseDb",-20}}},
        {"Cassette Walkman", {{"wobDepth",.5f},{"wobRate",1.2f},{"wobFlutter",.6f},{"drive",9},{"tone",5500},{"bits",14},{"n1Type",34},{"n1Level",.6f}}},
        {"VHS Memory", {{"wobDepth",.45f},{"wobRate",.4f},{"wobFlutter",.7f},{"tone",4500},{"bits",12},{"rateReduce",2},{"n1Type",36},{"n1Level",.6f}}},
        {"Broken Radio", {{"drive",14},{"tone",3000},{"bits",10},{"rateReduce",3},{"n1Type",42},{"n1Level",.7f},{"n2Type",45},{"n2Level",.4f}}},
        {"AM Radio Talk", {{"drive",12},{"tone",2800},{"bits",12},{"n1Type",41},{"n1Level",.6f},{"n2Type",39},{"n2Level",.3f}}},
        {"Walkie Chatter", {{"drive",16},{"tone",2200},{"bits",8},{"rateReduce",4},{"n1Type",40},{"n1Level",.7f},{"n2Type",49},{"n2Level",.3f}}},
        {"Lo-Fi Hip Hop", {{"wobDepth",.3f},{"wobRate",.5f},{"tone",6000},{"bits",12},{"rateReduce",2},{"n1Type",52},{"n1Level",.5f},{"n2Type",94},{"n2Level",.3f},{"noiseDb",-22}}},
        {"Lo-Fi Rainy Study", {{"wobDepth",.25f},{"drive",4},{"tone",5500},{"bits",14},{"n1Type",65},{"n1Level",.6f},{"n2Type",52},{"n2Level",.35f},{"noiseDb",-20}}},
        {"Rainy Window Vinyl", {{"wobDepth",.2f},{"tone",6500},{"n1Type",66},{"n1Level",.6f},{"n2Type",52},{"n2Level",.5f}}},
        {"Tape Stop Dream", {{"wobDepth",.9f},{"wobRate",.3f},{"wobFlutter",.8f},{"drive",5},{"tone",4000},{"n1Level",0}}},
        {"Seasick Tape", {{"wobDepth",1},{"wobRate",1.5f},{"wobFlutter",1},{"tone",5000},{"n1Type",34},{"n1Level",.5f}}},
        {"Crunchy 8-Bit", {{"wobDepth",0},{"bits",6},{"rateReduce",8},{"tone",12000},{"n1Type",87},{"n1Level",.3f}}},
        {"Game Boy", {{"wobDepth",0},{"bits",4},{"rateReduce",12},{"drive",8},{"tone",5000},{"n1Level",0}}},
        {"Telephone", {{"wobDepth",0},{"drive",14},{"tone",2500},{"bits",8},{"rateReduce",3},{"n1Type",41},{"n1Level",.4f}}},
        {"Haunted Hum", {{"wobDepth",.6f},{"wobRate",.3f},{"wobFlutter",.8f},{"drive",3},{"tone",4000},{"n1Type",22},{"n1Level",.5f},{"n2Type",97},{"n2Level",.6f}}},
        {"Horror Drone", {{"wobDepth",.7f},{"wobRate",.2f},{"tone",3000},{"n1Type",17},{"n1Level",.6f},{"n2Type",76},{"n2Level",.4f}}},
        {"Spaceship Interior", {{"wobDepth",.1f},{"tone",9000},{"n1Type",76},{"n1Level",.6f},{"n2Type",94},{"n2Level",.4f}}},
        {"Deep Space", {{"wobDepth",.4f},{"wobRate",.1f},{"tone",5000},{"n1Type",13},{"n1Level",.6f},{"n2Type",71},{"n2Level",.3f}}},
        {"Underwater Lo-Fi", {{"wobDepth",.5f},{"wobRate",.4f},{"wobFlutter",.5f},{"tone",1800},{"n1Type",98},{"n1Level",.6f},{"n2Type",72},{"n2Level",.3f}}},
        {"Cave Echo", {{"wobDepth",.1f},{"n1Type",97},{"n1Level",.6f},{"n2Type",56},{"n2Level",.3f}}},
        {"Cafe Ambience", {{"wobDepth",.1f},{"tone",7500},{"n1Type",95},{"n1Level",.6f},{"n2Type",52},{"n2Level",.3f}}},
        {"Thunderstorm", {{"wobDepth",0},{"tone",6000},{"n1Type",16},{"n1Level",.7f},{"n2Type",64},{"n2Level",.6f}}},
        {"Camping Night", {{"wobDepth",.1f},{"n1Type",60},{"n1Level",.6f},{"n2Type",68},{"n2Level",.3f}}},
        {"Ocean Dream", {{"wobDepth",.2f},{"wobRate",.2f},{"n1Type",71},{"n1Level",.7f},{"n2Type",18},{"n2Level",.5f}}},
        {"Forest Wind", {{"wobDepth",.1f},{"n1Type",68},{"n1Level",.6f},{"n2Type",75},{"n2Level",.4f}}},
        {"River Walk", {{"wobDepth",0},{"n1Type",72},{"n1Level",.6f},{"n2Type",74},{"n2Level",.3f}}},
        {"Night Train", {{"wobDepth",.15f},{"tone",5000},{"n1Type",80},{"n1Level",.6f},{"n2Type",20},{"n2Level",.5f}}},
        {"Airplane Window", {{"wobDepth",0},{"n1Type",79},{"n1Level",.7f},{"n2Type",78},{"n2Level",.3f}}},
        {"Old Computer", {{"wobDepth",0},{"bits",10},{"rateReduce",2},{"tone",6000},{"n1Type",84},{"n1Level",.5f},{"n2Type",83},{"n2Level",.4f}}},
        {"Dial-Up Dreams", {{"wobDepth",0},{"bits",8},{"rateReduce",4},{"n1Type",47},{"n1Level",.6f},{"n2Type",48},{"n2Level",.5f}}},
        {"CRT Television", {{"wobDepth",0},{"drive",4},{"tone",7000},{"n1Type",44},{"n1Level",.5f},{"n2Type",27},{"n2Level",.4f}}},
        {"TV Snow", {{"wobDepth",0},{"tone",10000},{"n1Type",43},{"n1Level",.8f}}},
        {"Dead Channel", {{"wobDepth",0},{"drive",10},{"n1Type",43},{"n1Level",.9f},{"n2Type",50},{"n2Level",.4f}}},
        {"Sci-Fi Lab", {{"wobDepth",0},{"bits",12},{"n1Type",90},{"n1Level",.5f},{"n2Type",89},{"n2Level",.4f}}},
        {"Robot Factory", {{"wobDepth",0},{"drive",12},{"bits",10},{"rateReduce",3},{"n1Type",91},{"n1Level",.6f},{"n2Type",77},{"n2Level",.5f}}},
        {"Geiger Zone", {{"wobDepth",0},{"drive",4},{"tone",6000},{"n1Type",86},{"n1Level",.7f},{"n2Type",21},{"n2Level",.3f}}},
        {"Glitch Lo-Fi", {{"wobDepth",0},{"bits",8},{"rateReduce",5},{"mix",.8f},{"n1Type",88},{"n1Level",.6f},{"n2Type",89},{"n2Level",.4f}}},
        {"Brown Noise Sleep", {{"wobDepth",0},{"tone",4000},{"duckOn",0},{"n1Type",2},{"n1Level",.7f},{"n2Type",12},{"n2Level",.3f}}},
        {"White Noise Sleep", {{"wobDepth",0},{"duckOn",0},{"n1Type",0},{"n1Level",.5f},{"n2Type",1},{"n2Level",.3f}}},
        {"Pink Focus", {{"wobDepth",0},{"duckOn",0},{"n1Type",1},{"n1Level",.7f}}},
        {"Blue Air Hiss", {{"wobDepth",0},{"n1Type",3},{"n1Level",.5f},{"n2Type",4},{"n2Level",.3f}}},
        {"Heartbeat Calm", {{"wobDepth",0},{"duckOn",0},{"n1Type",99},{"n1Level",.7f},{"n2Type",2},{"n2Level",.3f}}},
        {"Vintage Broadcast", {{"wobDepth",.2f},{"drive",8},{"tone",3500},{"n1Type",41},{"n1Level",.6f},{"n2Type",52},{"n2Level",.4f}}},
        {"Broken Cassette", {{"wobDepth",.8f},{"wobRate",2},{"wobFlutter",1},{"drive",10},{"bits",10},{"n1Type",34},{"n1Level",.8f},{"n2Type",35},{"n2Level",.5f}}},
        {"Bedroom Four-Track", {{"wobDepth",.3f},{"drive",9},{"tone",5000},{"nHum",.15f},{"humMains",0},{"n1Type",33},{"n1Level",.6f}}},
        {"Subtle Glue", {{"wobDepth",.1f},{"drive",5},{"tone",11000},{"nHiss",.2f},{"n1Level",0},{"noiseDb",-34}}},
        {"Heavy Destruction", {{"wobDepth",.6f},{"drive",22},{"bits",5},{"rateReduce",10},{"n1Type",87},{"n1Level",.5f},{"n2Type",89},{"n2Level",.5f}}},
    };
    return all;
}
