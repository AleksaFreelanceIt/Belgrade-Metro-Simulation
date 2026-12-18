
#ifndef RAILWAY_STATION_DOMAIN_METROLINE_H
#define RAILWAY_STATION_DOMAIN_METROLINE_H

#include <string>
#include <vector>
#include <cstddef>
#include <cstdint>

using namespace std;

/*Jedinstveni identifikatori*/
using LineId = uint32_t;
using StationId = uint32_t;
using TrackId = uint32_t;

class MetroLine {
private:
    /*Identifikacija linije*/
    LineId id;
    string name;

    /*Stanice i koloseci koji pripadaju liniji*/
    vector<StationId> stations;
    vector<TrackId> tracks;

    /*Interval izmedju polazaka (u minutima)*/
    int departureInterval;

    /*Da li je kretanje moguce u oba smera*/
    bool bidirectional;

public:
    /*Konstruktor*/
    MetroLine(
        LineId id,
        const string& name,
        int departureInterval,
        bool bidirectional
    );

    /* Getteri */
    LineId getId() const;

    const string& getName() const;

    const vector<StationId>& getStations() const;

    const vector<TrackId>& getTracks() const;

    int getDepartureInterval() const;

    bool isBidirectional() const;

    /* Dodavanje stanica i koloseka */
    bool addStation(StationId stationId);
    bool addTrack(TrackId trackId);

    /* Uklanjanje stanica i koloseka */
    bool removeStation(StationId stationId);
    bool removeTrack(TrackId trackId);

    /* Provera */
    bool containsStation(StationId stationId) const;
    bool containsTrack(TrackId trackId) const;

    /* Broj stanica i koloseka */
    size_t getStationCount() const;
    size_t getTrackCount() const;
};

#endif
