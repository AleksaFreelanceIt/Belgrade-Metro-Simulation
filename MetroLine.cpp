
#include "MetroLine.h"

#include <algorithm>
#include <stdexcept>

using namespace std;

/* Konstruktor */
MetroLine::MetroLine(
    LineId id,
    const string& name,
    int departureInterval,
    bool bidirectional
)
    : id(id),
      name(name),
      departureInterval(departureInterval),
      bidirectional(bidirectional)
{
    if (name.empty()) {
        throw invalid_argument(
            "Metro line name cannot be empty"
        );
    }

    if (departureInterval <= 0) {
        throw invalid_argument(
            "Departure interval must be positive"
        );
    }
}

/* Getteri */

LineId MetroLine::getId() const {
    return id;
}

const string& MetroLine::getName() const {
    return name;
}

const vector<StationId>&
MetroLine::getStations() const {
    return stations;
}

const vector<TrackId>&
MetroLine::getTracks() const {
    return tracks;
}

int MetroLine::getDepartureInterval() const {
    return departureInterval;
}

bool MetroLine::isBidirectional() const {
    return bidirectional;
}

/* Dodavanje stanice */

bool MetroLine::addStation(StationId stationId) {

    // Provera da li stanica vec postoji
    if (containsStation(stationId)) {
        return false;
    }

    stations.push_back(stationId);

    return true;
}

/* Dodavanje koloseka */

bool MetroLine::addTrack(TrackId trackId) {

    // Provera da li kolosek vec postoji
    if (containsTrack(trackId)) {
        return false;
    }

    tracks.push_back(trackId);

    return true;
}

/* Uklanjanje stanice */

bool MetroLine::removeStation(StationId stationId) {

    auto it = find(
        stations.begin(),
        stations.end(),
        stationId
    );

    if (it == stations.end()) {
        return false;
    }

    stations.erase(it);

    return true;
}

/* Uklanjanje koloseka */

bool MetroLine::removeTrack(TrackId trackId) {

    auto it = find(
        tracks.begin(),
        tracks.end(),
        trackId
    );

    if (it == tracks.end()) {
        return false;
    }

    tracks.erase(it);

    return true;
}

/* Provera postojanja stanice */

bool MetroLine::containsStation(
    StationId stationId
) const {

    return find(
        stations.begin(),
        stations.end(),
        stationId
    ) != stations.end();
}

/* Provera postojanja koloseka */

bool MetroLine::containsTrack(
    TrackId trackId
) const {

    return find(
        tracks.begin(),
        tracks.end(),
        trackId
    ) != tracks.end();
}

/* Broj stanica */

size_t MetroLine::getStationCount() const {
    return stations.size();
}

/* Broj koloseka */

size_t MetroLine::getTrackCount() const {
    return tracks.size();
}
