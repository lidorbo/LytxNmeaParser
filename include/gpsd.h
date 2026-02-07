/* gpsd.h -- minimal GPS data structures for NMEA parsing
 *
 * Simplified version containing only the essential structures needed
 * for storing GPS fix data from NMEA sentences.
 *
 * Original: Copyright (c) 2017 by the GPSD project
 * This simplified version: For Lytx GPS processing exercise
 */

#ifndef _GPSD_H_
#define _GPSD_H_

#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#ifdef __cplusplus
#include <cmath>
extern "C" {
#else
#include <math.h>
#endif

/* GPS fix modes */
#define MODE_NOT_SEEN   0   /* mode update not seen yet */
#define MODE_NO_FIX     1   /* no fix available */
#define MODE_2D         2   /* 2D fix (lat/lon) */
#define MODE_3D         3   /* 3D fix (lat/lon/altitude) */

/* GPS status values */
#define STATUS_NO_FIX   0
#define STATUS_FIX      1
#define STATUS_DGPS_FIX 2

/* NAN definition for systems that don't have it */
#ifndef NAN
#define NAN (0.0/0.0)
#endif

/**
 * GPS time structure
 */
typedef double timestamp_t;

/**
 * GPS fix data structure
 * This is the main structure to populate from NMEA data
 */
typedef struct {
    timestamp_t time;       /* Time of fix, Unix timestamp */
    int mode;               /* Mode of fix (MODE_NO_FIX, MODE_2D, MODE_3D) */
    double latitude;        /* Latitude in decimal degrees, positive = North */
    double longitude;       /* Longitude in decimal degrees, positive = East */
    double altitude;        /* Altitude in meters above mean sea level */
    double speed;           /* Speed over ground in meters/sec */
    double track;           /* Course over ground in degrees from true north */
    double climb;           /* Vertical speed in meters/sec */
    
    /* Error estimates */
    double eph;             /* Horizontal position error estimate in meters */
    double epv;             /* Vertical position error estimate in meters */
    double eps;             /* Speed error estimate in meters/sec */
    
    /* GPS quality indicators */
    int status;             /* GPS status (STATUS_NO_FIX, STATUS_FIX, etc.) */
    int satellites_used;    /* Number of satellites used in fix */
} gps_fix_t;

/**
 * Satellite data structure
 */
typedef struct {
    int PRN;                /* Satellite PRN number */
    int elevation;          /* Elevation in degrees */
    int azimuth;            /* Azimuth in degrees */
    int ss;                 /* Signal strength in dB */
    bool used;              /* Used in current fix? */
} satellite_t;

/**
 * GPS device data structure
 * Contains current fix and satellite information
 */
typedef struct {
    gps_fix_t fix;                  /* Current GPS fix */
    
    /* Satellite info */
    timestamp_t skyview_time;       /* Time of satellite data */
    int satellites_visible;         /* Number of satellites in view */
    satellite_t skyview[32];        /* Satellite data (max 32 satellites) */
    
    /* Device info */
    char device_path[128];          /* Path to GPS device/file */
    bool online;                    /* Is device online? */
} gps_data_t;

/**
 * Initialize a GPS fix structure with default values
 */
static inline void gps_fix_init(gps_fix_t *fix) {
    fix->time = NAN;
    fix->mode = MODE_NOT_SEEN;
    fix->latitude = NAN;
    fix->longitude = NAN;
    fix->altitude = NAN;
    fix->speed = NAN;
    fix->track = NAN;
    fix->climb = NAN;
    fix->eph = NAN;
    fix->epv = NAN;
    fix->eps = NAN;
    fix->status = STATUS_NO_FIX;
    fix->satellites_used = 0;
}

/**
 * Initialize a GPS data structure with default values
 */
static inline void gps_data_init(gps_data_t *data) {
    gps_fix_init(&data->fix);
    data->skyview_time = NAN;
    data->satellites_visible = 0;
    data->device_path[0] = '\0';
    data->online = false;
    
    for (int i = 0; i < 32; i++) {
        data->skyview[i].PRN = 0;
        data->skyview[i].elevation = 0;
        data->skyview[i].azimuth = 0;
        data->skyview[i].ss = 0;
        data->skyview[i].used = false;
    }
}

/**
 * Check if a GPS fix is valid
 */
static inline bool gps_fix_is_valid(const gps_fix_t *fix) {
#ifdef __cplusplus
    return (fix->mode >= MODE_2D && 
            !std::isnan(fix->latitude) && 
            !std::isnan(fix->longitude));
#else
    return (fix->mode >= MODE_2D && 
            !isnan(fix->latitude) && 
            !isnan(fix->longitude));
#endif
}

#ifdef __cplusplus
}
#endif

#endif /* _GPSD_H_ */