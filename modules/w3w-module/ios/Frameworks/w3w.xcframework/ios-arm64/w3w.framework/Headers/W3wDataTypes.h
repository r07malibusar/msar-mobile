//
// Copyright what3words ltd. (c) 2016
//

#import <Foundation/Foundation.h>
#import <CoreLocation/CoreLocation.h>
#import "W3wErrors.h"


// All the datatypes privately hold the c++ object they represent
// and have public accoessors to their members.  There are constructors
// that create the underlining c++ type


//////////////////////////////////////////////////////////////////////////////
// MARK: W3wErrorState


/// Contains a flag indicating if an error happened, and if so
/// have a string description of the error
@interface W3wErrorState: NSObject

/// flag indicating if an error happened
-(BOOL)is_error;

/// description of the error
-(NSString *_Nonnull)description;

@end


//////////////////////////////////////////////////////////////////////////////
// MARK: W3wCoordinates


/// Holds latitude and longitude
@interface W3wCoordinates: NSObject

/***
 * Creates a coordinate object
 * @param lat The latitude
 * @param lng The longitude
 * @param error Error if any
 */
- (instancetype _Nonnull)initWithLat:(double)lat lng:(double)lng error:(NSError *_Nullable*_Nullable)error __attribute__((swift_error(nonnull_error))) NS_SWIFT_NAME(init(lat:lng:));

/***
 * Find the nearest place name to a `coordinates`.
 * @param coordinates A CoreLocation CLLocationCoordinate2D coordinate type
 * @param error Error if any
 */
- (instancetype _Nonnull)initWithCoordinates:(CLLocationCoordinate2D)coordinates error:(NSError *_Nullable*_Nullable)error __attribute__((swift_error(nonnull_error))) NS_SWIFT_NAME(init(coordinates:));

/***
 The latitude
 */
-(double)lat;

/***
 The longitude
 */
-(double)lng;

/***
 determine if the latitude and longitude are a valid place on earth
 * @param lat The latitude
 * @param lng The longitude
 */
+(W3wErrorState *_Nonnull)is_valid:(double)lat lng:(double)lng;

/***
 determine if the latitude and longitude are a valid place on earth
 * @param lat The latitude
 * @param lng The longitude
 */
+(W3wErrorState *_Nonnull)are_valid:(double)lat lng:(double)lng;

/***
 Convenience static function to make a W3wCoordinates from (lat, lng)
 * @param lat The latitude
 * @param lng The longitude
 * @param error Error if any
 */
+(W3wCoordinates *_Nonnull)lat:(double)lat lng:(double)lng error:(NSError *_Nullable*_Nullable)error __attribute__((swift_error(nonnull_error)));

/***
 Convenience static function to make a W3wCoordinates from a Core Location CLLocationCoordinate2D
 * @param coordinates a CLLocationCoordinate2D
 */
+(W3wCoordinates *_Nonnull)coordinates:(CLLocationCoordinate2D)coordinates error:(NSError *_Nullable*_Nullable)error __attribute__((swift_error(nonnull_error)));

@end


//////////////////////////////////////////////////////////////////////////////
// MARK: W3wDistance

/// contains a measure of distance
@interface W3wDistance: NSObject

/***
 * Creates a distance object
 * @param meters The distance specified in meters
 */
-(instancetype _Nonnull)initWithMeters:(double)meters NS_SWIFT_NAME(init(meters:));

/***
 * Creates a distance object
 * @param kilometers The distance specified in kilometers
 */
-(instancetype _Nonnull)initWithKilometers:(double)kilometers NS_SWIFT_NAME(init(kilometers:));

/***
 * Creates a distance object
 * @param miles The distance specified in miles
 */
-(instancetype _Nonnull)initWithMiles:(double)miles NS_SWIFT_NAME(init(miles:));

/***
 * Creates a distance object
 * @param yards The distance specified in yards
 */
-(instancetype _Nonnull)initWithYards:(double)yards NS_SWIFT_NAME(init(yards:));


/***
 The distance in meters
 */
-(double)meters;

/***
 The distance in kilometers
 */
-(double)kilometers;

/***
 The distance in miles
 */
-(double)miles;

/***
 The distance in yards
 */
-(double)yards;

/***
 Convenience static function to make a W3wDistance
 * @param meters The distance specified in meters
 */
+(W3wDistance *_Nonnull)meters:(double)meters;

@end


//////////////////////////////////////////////////////////////////////////////
// MARK: W3wBoundingBox


/// represents a greographic rectangle
@interface W3wBoundingBox: NSObject

/***
 * Creates a bounding box object
 * @param sw The southwest corner of the rectangle
 * @param ne The northeast corner of the rectangle
 * @param error Error if any
 */
- (instancetype _Nonnull)initWithSw:(W3wCoordinates *_Nonnull)sw ne:(W3wCoordinates *_Nonnull)ne error:(NSError *_Nullable*_Nullable)error __attribute__((swift_error(nonnull_error))) NS_SWIFT_NAME(init(sw:ne:));

/***
 The southwest corner fo the box
 */
- (W3wCoordinates *_Nonnull)sw;

/***
 The northeast corner of the box
 */
- (W3wCoordinates *_Nonnull)ne;

/***
 determines if the two coordinates are coorectly to the northeast and southwest of each other
 * @param sw The southwest corner of the rectangle
 * @param ne The northeast corner of the rectangle
 */
+ (W3wErrorState *_Nonnull)is_valid:(W3wCoordinates *_Nonnull)sw ne:(W3wCoordinates *_Nonnull)ne;

/***
 determines if the two coordinates are coorectly to the northeast and southwest of each other
 * @param sw The southwest corner of the rectangle
 * @param ne The northeast corner of the rectangle
 */
+ (W3wErrorState *_Nonnull)are_valid:(W3wCoordinates *_Nonnull)sw ne:(W3wCoordinates *_Nonnull)ne;

@end


//////////////////////////////////////////////////////////////////////////////
// MARK: W3wCircle

/// represents a geographic circle
@interface W3wCircle: NSObject

/***
 * Creates a bounding box object
 * @param centre The centre of the circle
 * @param radius The radius of the circle
 * @param error Error if any
 */
- (instancetype _Nonnull)initWithCentre:(W3wCoordinates *_Nonnull)centre radius:(W3wDistance *_Nonnull)radius error:(NSError *_Nullable*_Nullable)error __attribute__((swift_error(nonnull_error))) NS_SWIFT_NAME(init(centre:radius:));

/***
 * Creates a bounding box object
 * @param centre The centre of the circle
 * @param radius The radius of the circle
 * @param error Error if any
 */
- (instancetype _Nonnull)initWithCoordinates:(CLLocationCoordinate2D)centre radius:(W3wDistance *_Nonnull)radius error:(NSError *_Nullable*_Nullable)error __attribute__((swift_error(nonnull_error))) NS_SWIFT_NAME(init(centre:radius:));

/***
 The centre of the circle
 */
- (W3wCoordinates *_Nonnull)centre;

/***
 The radius of the circle
 */
- (W3wDistance *_Nonnull)radius;

/***
 determines if the parameters would make a valid circle
 * @param centre The centre of the circle
 * @param radius The radius of the circle
 */
+ (W3wErrorState *_Nonnull)is_valid:(W3wCoordinates *_Nonnull)centre radius:(W3wDistance *_Nonnull)radius;
@end


//////////////////////////////////////////////////////////////////////////////
// MARK: W3wPolygon

/**
 Represents a geographic polygon. The polygon should be closed, i.e. the first
 Coordinates element should be repeated as the last element; also it should
 contain at least 4 entries. Violating either of these constraints will raise
 an @ref InvalidArgumentError.
*/
@interface W3wPolygon: NSObject

/***
 * Creates a polygon object
 * @param polygon Array of W3wCoordinates
 * @param error Error if any
 */
- (instancetype _Nullable)initWithPoints:(NSArray<W3wCoordinates *> *_Nonnull)polygon error:(NSError *_Nullable*_Nullable)error __attribute__((swift_error(nonnull_error))) NS_SWIFT_NAME(init(points:));

/// the coordinates in the polygon
-(NSArray<W3wCoordinates *> *_Nonnull)points;

/***
 Determines if the parameters would make a valid polygon. The polygon should be closed,
 i.e. the first Coordinates element should be repeated as the last element; also it should
 contain at least 4 entries. Violating either of these constraints will raise an error
 * @param polygon Array of W3wCoordinates
 */
+ (W3wErrorState *_Nonnull)is_valid:(NSArray<W3wCoordinates *> *_Nonnull)polygon;

@end


//////////////////////////////////////////////////////////////////////////////
// MARK: W3wLanguage

/// Represents an ISO 639-1 lowercase `two letter' language code and an optional locale.
@interface W3wLanguage: NSObject

/// @param code A supported 3 word address language as an [ISO 639-1](https://en.wikipedia.org/wiki/List_of_ISO_639-1_codes) 2 letter code
/// @param error Error if any
- (instancetype _Nonnull)initWithCode:(NSString *_Nonnull)code error:(NSError *_Nullable*_Nullable)error __attribute__((swift_error(nonnull_error))) NS_SWIFT_NAME(init(code:));

/// @param locale A supported language as an [ISO 639-1](https://en.wikipedia.org/wiki/List_of_ISO_639-1_codes) 2 letter code followed by a '_' and a two letter locale code
- (instancetype _Nonnull)initWithLocale:(NSString *_Nonnull)locale error:(NSError *_Nullable*_Nullable)error __attribute__((swift_error(nonnull_error))) NS_SWIFT_NAME(init(locale:));

/***
 A supported 3 word address language as an [ISO 639-1]
 */
-(NSString *_Nonnull)code;

/***
 locale A supported language as an [ISO 639-1] 2 letter code followed by a '_' and a two letter locale code
 */
-(NSString *_Nonnull)locale;

/***
 A convenience function to make a W3wLanguage form a locale
 @param locale A supported language as an [ISO 639-1](https://en.wikipedia.org/wiki/List_of_ISO_639-1_codes) 2 letter code followed by a '_' and a two letter locale code
*/
+(W3wLanguage *_Nonnull)locale:(NSString *_Nonnull)locale error:(NSError *_Nullable*_Nullable)error __attribute__((swift_error(nonnull_error)));


/***
 Validate code format
 @param code A supported language as an [ISO 639-1](https://en.wikipedia.org/wiki/List_of_ISO_639-1_codes) 2 letter code followed by a '_' and a two letter locale code
 */
+(W3wErrorState *_Nonnull)is_valid:(NSString *_Nonnull)code;

/// convenience static variable for English
+ (W3wLanguage *_Nonnull)english;
@end


//////////////////////////////////////////////////////////////////////////////
// MARK: W3wCountry


/// Represents an ISO 3166-1 aplpha-2 code, e.g. "GB"
@interface W3wCountry: NSObject

/// @param code an ISO 3166-1 aplpha-2 code, e.g. "GB"
/// @param error Error if any
-(instancetype _Nonnull)initWithCode:(NSString *_Nonnull)code error:(NSError *_Nullable*_Nullable)error __attribute__((swift_error(nonnull_error))) NS_SWIFT_NAME(init(code:));

/***
 The ISO 3166-1 aplpha-2 code, e.g. "GB" help by this object
 */
-(NSString *_Nonnull)code;

/***
 Validate code format
 @param code A supported language as an [ISO 639-1](https://en.wikipedia.org/wiki/List_of_ISO_639-1_codes) 2 letter code followed by a '_' and a two letter locale code
 */
+(W3wErrorState *_Nonnull)is_valid:(NSString *_Nonnull)code;

@end


//////////////////////////////////////////////////////////////////////////////
// MARK: W3wCountries

/// Holds an array of W3wCountry
@interface W3wCountries: NSObject

/// @param countries and array if W3wCountries
-(instancetype _Nullable)initWithCountries:(NSArray<W3wCountry *> *_Nonnull)countries error:(NSError *_Nullable*_Nullable)error __attribute__((swift_error(nonnull_error))) NS_SWIFT_NAME(init(countries:));

-(NSArray<W3wCountry *> *_Nonnull)as_array;
@end


//////////////////////////////////////////////////////////////////////////////
// MARK: W3wSuggestion

/// A 3 word address the user might have meant to input along with informaiton about that address.
@interface W3wSuggestion: NSObject

/// A UTF-8 encoded 3 word address. E.g. `index.home.raft`.
-(NSString *_Nonnull)threeWordAddress;

/// A language object.
-(W3wLanguage *_Nonnull)language;

/// The distance to the focus or NULL if there is no focus..
-(W3wDistance *_Nullable)distanceToFocus;

/// the country that the suggestion is in
-(W3wCountry *_Nonnull)country;

/// The nearest place to the 3 word address with high population, or `nullopt` if there is no such place. E.g. `Bayswater, London`.
-(NSString *_Nullable)nearestPlace;

@end


//////////////////////////////////////////////////////////////////////////////
// MARK: W3wGridLine

/// Represents a line in the what3words grid. All lines are north-south or east-west.
@interface W3wGridLine: NSObject

/// @param start coordinate for the start of the line
/// @param end coordinate for the end of the line
- (instancetype _Nonnull)initWithStart:(W3wCoordinates *_Nonnull)start end:(W3wCoordinates *_Nonnull)end error:(NSError *_Nullable*_Nullable)error __attribute__((swift_error(nonnull_error))) NS_SWIFT_NAME(init(start:end:));

/// start coordinate for the start of the line
-(W3wCoordinates *_Nonnull)start;

/// end coordinate for the end of the line
-(W3wCoordinates *_Nonnull)end;

/***
 Validates coordinates' orientation.
 @param start coordinate for the start of the line
 @param end coordinate for the end of the line
 */
+ (W3wErrorState *_Nonnull)is_valid:(W3wCoordinates *_Nonnull)start end:(W3wCoordinates *_Nonnull)end;

/***
 Validates coordinates' orientation.
 @param start coordinate for the start of the line
 @param end coordinate for the end of the line
 */
+ (W3wErrorState *_Nonnull)are_valid:(W3wCoordinates *_Nonnull)start end:(W3wCoordinates *_Nonnull)end;

@end


//////////////////////////////////////////////////////////////////////////////
// MARK: W3wAutosuggestInputType


/// A strongly-typed autosuggest input type.
@interface W3wAutosuggestInputType: NSObject

/***
 A strongly-typed autosuggest input type. Predefined static constructors
 are available for most types
 @param type A string representing the input type
 */
-(instancetype _Nonnull)initWithType:(NSString *_Nonnull)type error:(NSError *_Nullable*_Nullable)error __attribute__((swift_error(nonnull_error))) NS_SWIFT_NAME(init(type:));

/// the string representing the input type
-(NSString *_Nonnull)name;

/// returns an array of all the currently available types
+ (NSArray<W3wAutosuggestInputType *> *_Nonnull)getAvailable;

/// returns a text inputtype
+ (W3wAutosuggestInputType *_Nonnull)text;

/// returns a vocon_hybrid inputtype
+ (W3wAutosuggestInputType *_Nonnull)vocon_hybrid;

/// returns a nmdpAsr inputtype
+ (W3wAutosuggestInputType *_Nonnull)nmdpAsr;

/// returns a genericVoice inputtype
+ (W3wAutosuggestInputType *_Nonnull)genericVoice;

/// returns a speechmatics inputtype
+ (W3wAutosuggestInputType *_Nonnull)speechmatics;

/// returns a mihup inputtype
+ (W3wAutosuggestInputType *_Nonnull)mihup;

/// returns a mawdoo3 inputtype
+ (W3wAutosuggestInputType *_Nonnull)mawdoo3;

/// returns a ocrSdk inputtype
+ (W3wAutosuggestInputType *_Nonnull)ocrSdk;

/// returns a ocrSdk inputtype
+ (W3wAutosuggestInputType *_Nonnull)vinBigData;

@end


//////////////////////////////////////////////////////////////////////////////
// MARK: W3wAutosuggestOption


@interface W3wAutosuggestOption: NSObject
-(instancetype _Nonnull)initWithLanguage:(W3wLanguage *_Nonnull)language NS_SWIFT_NAME(init(language:));
-(instancetype _Nonnull)initWithNResults:(uint)nResults NS_SWIFT_NAME(init(nResults:));
-(instancetype _Nonnull)initWithFocus:(W3wCoordinates *_Nonnull)focus NS_SWIFT_NAME(init(focus:));
-(instancetype _Nonnull)initWithNFocusResults:(uint)nFocusResults NS_SWIFT_NAME(init(nFocusResults:));
-(instancetype _Nonnull)initWithPreferLand:(BOOL)preferLand NS_SWIFT_NAME(init(nPreferLand:));
-(instancetype _Nonnull)initWithClipToCircle:(W3wCircle *_Nonnull)circle NS_SWIFT_NAME(init(clipTo:));
-(instancetype _Nonnull)initWithClipToBoundingBox:(W3wBoundingBox *_Nonnull)boundingBox NS_SWIFT_NAME(init(clipTo:));
-(instancetype _Nonnull)initWithClipToPolygon:(W3wPolygon *_Nonnull)polygon NS_SWIFT_NAME(init(clipTo:));
-(instancetype _Nonnull)initWithClipToCountry:(W3wCountry *_Nonnull)country NS_SWIFT_NAME(init(clipTo:));
-(instancetype _Nonnull)initWithClipToCountries:(W3wCountries *_Nonnull)countries NS_SWIFT_NAME(init(clipTo:));
-(instancetype _Nonnull)initWithInputType:(W3wAutosuggestInputType *_Nonnull)inputType NS_SWIFT_NAME(init(inputType:));


+(W3wAutosuggestOption *_Nullable)language:(W3wLanguage *_Nonnull)language;
+(W3wAutosuggestOption *_Nullable)nResults:(uint)nResults;
+(W3wAutosuggestOption *_Nullable)focus:(W3wCoordinates *_Nonnull)focus;
+(W3wAutosuggestOption *_Nullable)nFocusResults:(uint)nFocusResults;
+(W3wAutosuggestOption *_Nullable)preferLand:(BOOL)preferLand NS_SWIFT_NAME(init(nPreferLand:));
+(W3wAutosuggestOption *_Nullable)clipToCircle:(W3wCircle *_Nonnull)circle NS_SWIFT_NAME(clipTo(_:));
+(W3wAutosuggestOption *_Nullable)clipToBoundingBox:(W3wBoundingBox *_Nonnull)boundingBox NS_SWIFT_NAME(clipTo(_:));
+(W3wAutosuggestOption *_Nullable)clipToPolygon:(W3wPolygon *_Nonnull)polygon NS_SWIFT_NAME(clipTo(_:));
+(W3wAutosuggestOption *_Nullable)clipToCountry:(W3wCountry *_Nonnull)country NS_SWIFT_NAME(clipTo(_:));
+(W3wAutosuggestOption *_Nullable)clipToCountries:(W3wCountries *_Nonnull)countries NS_SWIFT_NAME(clipTo(_:));
+(W3wAutosuggestOption *_Nullable)inputType:(W3wAutosuggestInputType *_Nonnull)inputType NS_SWIFT_NAME(inputType(_:));

@end


//////////////////////////////////////////////////////////////////////////////
// MARK: W3wEngineType


/// A strongly-typed autosuggest input type.
@interface W3wEngineType: NSObject

/***
 A strongly-typed engine type. Predefined static constructors
 are available for most types
 @param type A string representing the input type
 */
-(instancetype _Nonnull)initWithType:(NSString *_Nonnull)type error:(NSError *_Nullable*_Nullable)error __attribute__((swift_error(nonnull_error))) NS_SWIFT_NAME(init(type:));

/// the string representing the input type
-(NSString *_Nonnull)name;

/// returns an array of all the currently available types
+ (NSArray<W3wEngineType *> *_Nonnull)getAvailable;

/// returns a engineType
+ (W3wEngineType *_Nonnull)server;
+ (W3wEngineType *_Nonnull)device;


@end


//////////////////////////////////////////////////////////////////////////////
// MARK: W3wEngineOption


@interface W3wEngineOption: NSObject

- (instancetype _Nonnull)initWithEngineType:(W3wEngineType *_Nonnull)engineType NS_SWIFT_NAME(init(engineType:));


/// For maximal performance, assign at least 55 MBytes per language of interest.
/// If this option is not used, memory is capped at 1 MByte.
/// @param size Maximum amount of memory used to cache autosuggest results. Measured in megabytes.
- (instancetype _Nonnull)initWithCacheSize:(const size_t)size;

+ (W3wEngineOption *_Nullable)engineType:(W3wEngineType *_Nonnull)engineType;


@end
