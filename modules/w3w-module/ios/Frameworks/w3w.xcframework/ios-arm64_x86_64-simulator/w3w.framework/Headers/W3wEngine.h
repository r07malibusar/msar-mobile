//
// Copyright what3words ltd. (c) 2016
//

#import <Foundation/Foundation.h>
#import <CoreLocation/CoreLocation.h>
#import "W3wDataTypes.h"

/**
 * Software Interface for accessing the what3words geocoding algorithm.
 */
@interface W3wEngine: NSObject


/*
 Create a what3words Engine
 @param dataPath Path to the what3words data files
 @param options Engine Options, such as device or server
 @param error NSError that will be filled in case the sdk wasn't initialised
 @return W3wEngine instance
 */
- (W3wEngine *_Nullable)initEngineWithDataPath:(NSString *_Nullable)dataPath options:(NSArray<W3wEngineOption *> *_Nullable)options error:(NSError *_Nullable __autoreleasing *_Nullable)error NS_SWIFT_NAME(init(dataPath:options:));


///*
// Create a what3words Engine
// @param options Engine Options, such as device or server
// @param error NSError that will be filled in case the sdk wasn't initialised
// @return W3wEngine instance
// */
//- (W3wEngine *_Nullable)initEngineWithOptions:(NSArray<W3wEngineOption *> *_Nullable)options error:(NSError *_Nullable __autoreleasing *_Nullable)error NS_SWIFT_NAME(init(options:));
//
//
///*
// Create a what3words Engine
// @param error NSError that will be filled in case the sdk wasn't initialised
// @return W3wEngine instance
// */
//- (W3wEngine *_Nullable)initEngineWithError:(NSError *_Nullable __autoreleasing *_Nullable)error NS_SWIFT_NAME(init());


/**
 Depricated
 Create a fast, memory-intensive Engine to be used on servers.
 @param error NSError that will be filled in case the sdk wasn't initialised
 @return W3wEngine instance
 */
+ (W3wEngine *_Nullable)newServerEngineWithError:(NSError *_Nullable __autoreleasing *_Nullable)error __deprecated_msg("Use makeEngine() instead.");
  

/**
 Depricated
 Create a fast, memory-intensive Engine to be used on servers.
 @param w3wDataPath Path to the what3words data files
 @param error NSError that will be filled in case the sdk wasn't initialised
 @return W3wEngine instance
 */
+ (W3wEngine *_Nullable)newServerEngineWithW3wDataPath:(NSString *_Nullable)w3wDataPath error:(NSError *_Nullable __autoreleasing *_Nullable)error NS_SWIFT_NAME(newServerEngine(w3wDataPath:)) __deprecated_msg("Use makeEngine() instead.");
  

/**
 Depricated
 Create an Engine with a tiny memory footprint, for phones, tablets and embedded devices.
 @param error NSError that will be filled in case the sdk wasn't initialised
 @return W3wEngine instance
 */
+ (W3wEngine *_Nullable)newDeviceEngineWithError:(NSError *_Nullable __autoreleasing *_Nullable)error __deprecated_msg("Use makeEngine() instead.");
  

/**
 Depricated
 Create an Engine with a tiny memory footprint, for phones, tablets and embedded devices.

 @param w3wDataPath Path to the what3words data files
 @param error NSError that will be filled in case the sdk wasn't initialised
 @return W3wEngine instance
 */
+ (W3wEngine *_Nullable)newDeviceEngineWithW3wDataPath:(NSString *_Nullable)w3wDataPath error:(NSError *_Nullable __autoreleasing *_Nullable)error NS_SWIFT_NAME(newDeviceEngine(w3wDataPath:)) __deprecated_msg("Use makeEngine() instead.");


/**
Return a pointer to the c++ engine object
*/
- (void *_Nullable)get_engine NS_SWIFT_NAME(get_engine());


/**
 * Reverse geocodes a set of coordinates to a 3 word address, displayed according to the specified language.
 * @param coordinates W3wCoordinates containing the coordinates to be reverse geocoded
 * @param language A language class containing a 2 letter language code [ISO 639-1](https://en.wikipedia.org/wiki/List_of_ISO_639-1_codes) and 2 letter code for locale
 * @return A GeocodeResult instance containing the 3 word address, its coordinates and language code or nil if no result found
 */
- (NSString *_Nullable)convertTo3WA:(W3wCoordinates *_Nonnull)coordinates language:(W3wLanguage *_Nonnull)language error:(NSError *_Nullable __autoreleasing *_Nullable)error NS_SWIFT_NAME(convertTo3WA(coordinates:language:));


/**
 * Forward geocodes a valid 3 word address to coordinates and associated metadata
 * @param threeWordAddress String containing exactly 3 words representing a valid 3 word address with a period separator
 * @return A W3wPosition instance containing the 3 word address, its coordinates, bounding box and language code or nil if no result found
 */
- (W3wCoordinates *_Nullable)convertToCoordinates:(NSString *_Nonnull)threeWordAddress error:(NSError *_Nullable __autoreleasing *_Nullable)error NS_SWIFT_NAME(convertToCoordinates(threeWordAddress:));


/**
 * Returns a list of 3 word addresses based on user input and other parameters.
 * @param input The full or partial 3 word address to obtain suggestions for. At minimum this must be the first two complete words plus at least one character from the third word.
 * @return An array of W3WSuggestions
 * throws W3WSdkError
*/
- (NSArray<W3wSuggestion *> *_Nullable)autosuggest:(NSString *_Nonnull)input error:(NSError *_Nullable __autoreleasing *_Nullable)error NS_SWIFT_NAME(autosuggest(input:));


/**
 * Returns a list of 3 word addresses based on user input and other parameters.
 * @param input The full or partial 3 word address to obtain suggestions for. At minimum this must be the first two complete words plus at least one character from the third word.
 * @param options are provided as an array of W3SdkOption objects.
 * @return An array of W3WSuggestions
 * throws W3WSdkError
 */
- (NSArray<W3wSuggestion *> *_Nullable)autosuggest:(NSString *_Nonnull)input options:(NSArray<W3wAutosuggestOption *> *_Nullable)options error:(NSError *_Nullable __autoreleasing *_Nullable)error NS_SWIFT_NAME(autosuggest(input:options:));


/**
 Determine the language of a 3 word address.
 E.g. \code{.cpp} engine.language_of_3wa("soon.yard.brains") \endcode
 @param threeWordAddress A 3 word address. It must satisfy the requirements of /ref is_valid_3wa.
 @return the language of the three_word_address, or `nullopt` if \p three_word_address is not a 3 word address in any available language.
*/
- (W3wLanguage *_Nullable)languageOf3wa:(NSString *_Nonnull)threeWordAddress error:(NSError *_Nullable __autoreleasing *_Nullable)error NS_SWIFT_NAME(language(words:));


/**
 * Obtain the what3words 3m x 3m squares gridlines for some `bounds`.
 * @param boundingBox The area to cover with gridlines.
 * return Array of W3wGridLine objects
 */
- (NSArray<W3wGridLine *> *_Nullable)gridSection:(W3wBoundingBox *_Nonnull)boundingBox error:(NSError *_Nullable __autoreleasing *_Nullable)error NS_SWIFT_NAME(gridSection(boundingBox:));


/**
 * Obtain the what3words 3m x 3m square which a `coordinates` sits in.
 * @param coordinates The coordinates to find the square for.
 * return BoundingBox struct
 */
- (W3wBoundingBox *_Nullable)gridSquare:(W3wCoordinates *_Nonnull)coordinates error:(NSError *_Nullable __autoreleasing *_Nullable)error NS_SWIFT_NAME(gridSquare(coordinates:));


/**
 * Find the country a `coordinates` is contained within.
 * @param coordinates Position coordinates
 * return NSString object
 */
- (W3wCountry *_Nullable)country:(W3wCoordinates *_Nonnull)coordinates error:(NSError *_Nullable __autoreleasing *_Nullable)error NS_SWIFT_NAME(country(coordinates:));


/**
 * Find the nearest place name to a `coordinates`.
 * @param coordinates Position coordinates
 * @param language Place language
 * return W3wPlace object
 */
- (NSString *_Nullable)nearestPlace:(W3wCoordinates *_Nonnull)coordinates language:(W3wLanguage *_Nonnull)language error:(NSError *_Nullable __autoreleasing *_Nullable)error NS_SWIFT_NAME(nearestPlace(coordinates:language:));


/**
 * Obtain the list of available w3w languages to load
 * return Array of W3wLanguage with language codes
 */
- (NSArray<W3wLanguage *> *_Nonnull)availableLanguages;


/**
 * Obtain the list of available w3w languages to load
 * @param voiceSupport Set to true to filter by languages that support generic voice
 * return Array of W3wLanguage with language codes
 */
- (NSArray<W3wLanguage *> *_Nonnull)availableLanguages:(BOOL)voiceSupport NS_SWIFT_NAME(availableLanguages(voiceSupport:));


/**
 Extracts all 3 word addresses from a piece of text.
 
 @param text Any UTF-8 encoded piece of text.
 @return A `std::vector` with all the valid 3 word addresses present in \p text.
 */
- (NSArray<NSString *> *_Nonnull)extract_3was:(NSString *_Nonnull)text;


/**
 * Get the current version of the what3words iOS SDK that is in use
 * @return what3words iOS SDK version number
 */
@property (readonly, retain) NSString *_Nonnull version;


/**
 * Get the current version of the what3words iOS SDK data files that are in use
 * @return what3words iOS SDK data files version number
 */
@property (readonly, retain) NSString *_Nonnull dataVersion;

@end
