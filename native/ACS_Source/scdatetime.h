#pragma once

class SCDateTime;

#define SCDATETIME_SUPPORT_CHRONO 1

#ifdef SCDATETIME_SUPPORT_CHRONO
#include <chrono>
#endif
#include <cstdint>  // std::int64_t
#include <math.h>  // ceil, floor, fabs
#include <string.h>  // stricmp
#include <time.h>  // time_t


// A date in the number of days since EPOCH.
typedef int t_SCDate;

// A time of day in the number of seconds since midnight.
typedef int t_SCTime;

enum MonthEnum
{ JANUARY = 1
, FEBRUARY = 2
, MARCH = 3
, APRIL = 4
, MAY = 5
, JUNE = 6
, JULY = 7
, AUGUST = 8
, SEPTEMBER = 9
, OCTOBER = 10
, NOVEMBER = 11
, DECEMBER = 12
};

static const char* FULL_NAME_FOR_MONTH[13] = {"", "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
static const char* SHORT_NAME_FOR_MONTH[13] = {"", "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
static const int DAYS_IN_MONTH[13] = {0, 31, 28, 31,  30,  31,  30,  31,  31,  30,  31,  30,  31};
static const int DAYS_IN_YEAR_AT_MONTH_END[13]   = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365};
static const char FUTURES_CODE_FOR_MONTH[13] = {'\0', 'F', 'G', 'H', 'J', 'K', 'M', 'N', 'Q', 'U', 'V', 'X', 'Z'};

enum DayOfWeekEnum
{ DAY_OF_WEEK_NOT_SET = -1
, SUNDAY = 0
, MONDAY = 1
, TUESDAY = 2
, WEDNESDAY = 3
, THURSDAY = 4
, FRIDAY = 5
, SATURDAY = 6
};

enum DayOfWeekMondayBasedEnum
{ DAY_OF_WEEK_MONDAY_BASED_NOT_SET = -1
, MONDAY_MONDAY_BASED = 0
, TUESDAY_MONDAY_BASED = 1
, WEDNESDAY_MONDAY_BASED = 2
, THURSDAY_MONDAY_BASED = 3
, FRIDAY_MONDAY_BASED = 4
, SATURDAY_MONDAY_BASED = 5
, SUNDAY_MONDAY_BASED = 6
};

const double DATETIME_UNSET_DOUBLE = 0;
const int64_t DATETIME_UNSET = 0;

static const char* FULL_NAME_FOR_DAY_OF_WEEK[7] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
static const char* SHORT_NAME_FOR_DAY_OF_WEEK[7] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
static const char* TWO_CHAR_NAME_FOR_DAY_OF_WEEK[7] = {"Su", "Mo", "Tu", "We", "Th", "Fr", "Sa"};

static const int32_t DAYS_IN_YEAR = 365;  // Approximate

static const int MONTHS_PER_YEAR = 12;
static const int DAYS_PER_WEEK = 7;  // number of days in a week
static const int HOURS_PER_DAY = 24;  // number of hours in a day
static const int MINUTES_PER_HOUR = 60;  // number of minutes in an hour
static const int SECONDS_PER_MINUTE = 60;  // number of seconds in a minute
static const int MILLISECONDS_PER_SECOND = 1000;  // number of milliseconds in a second
static const std::int64_t MICROSECONDS_PER_MILLISECOND = 1000;  // number of microseconds in a millisecond
static const int NANOSECONDS_PER_MICROSECOND = 1000;  // number of nanoseconds in a microsecond

static const int MINUTES_PER_DAY = MINUTES_PER_HOUR*HOURS_PER_DAY;  // number of minutes in a day = 1 440
static const int SECONDS_PER_DAY = SECONDS_PER_MINUTE*MINUTES_PER_DAY;  // number of seconds in a day = 86 400
static const int SECONDS_PER_HOUR = SECONDS_PER_MINUTE*MINUTES_PER_HOUR;  // number of seconds in an hour = 3 600
static const int MILLISECONDS_PER_DAY = MILLISECONDS_PER_SECOND*SECONDS_PER_DAY;  // number of milliseconds in a day = 86 400 000
static const int MILLISECONDS_PER_HOUR = MILLISECONDS_PER_SECOND*SECONDS_PER_HOUR;  // number of milliseconds in an hour = 3 600 000
static const int MILLISECONDS_PER_MINUTE = MILLISECONDS_PER_SECOND*SECONDS_PER_MINUTE;  // number of milliseconds in a minute = 60 000
static const std::int64_t MICROSECONDS_PER_DAY = MICROSECONDS_PER_MILLISECOND*MILLISECONDS_PER_DAY;  // number of microseconds in a day = 86 400 000 000
static const std::int64_t MICROSECONDS_PER_HOUR = MICROSECONDS_PER_MILLISECOND*MILLISECONDS_PER_HOUR;  // number of microseconds in an hour = 3 600 000 000
static const std::int64_t MICROSECONDS_PER_MINUTE = MICROSECONDS_PER_MILLISECOND*MILLISECONDS_PER_MINUTE;  // number of microseconds in a minute = 60 000 000
static const std::int64_t MICROSECONDS_PER_SECOND = MICROSECONDS_PER_MILLISECOND*MILLISECONDS_PER_SECOND;  // number of microseconds in a second = 1 000 000
static const std::int64_t NANOSECONDS_PER_DAY = NANOSECONDS_PER_MICROSECOND*MICROSECONDS_PER_DAY;  // number of nanoseconds in a day = 86 400 000 000 000
static const std::int64_t NANOSECONDS_PER_SECOND = NANOSECONDS_PER_MICROSECOND*MICROSECONDS_PER_SECOND;  // number of nanoseconds in a second = 1 000 000 000
static const std::int64_t NANOSECONDS_PER_MILLISECOND = NANOSECONDS_PER_MICROSECOND*MICROSECONDS_PER_MILLISECOND;  // number of nanoseconds in a millisecond = 1 000 000

static const int EPOCH_YEAR = 1899;
static const int EPOCH_MONTH = 12;
static const int EPOCH_DAY = 30;

static const int SCDATETIME_UNIX_EPOCH_DATE = 25569;  // 1970-01-01
static const double SCDATETIME_UNIX_EPOCH = 25569.0;  // 1970-01-01 00:00:00

#ifdef SCDATETIME_SUPPORT_CHRONO
// This is the SCDateTime epoch (1899-12-30 00:00:00) as a system_clock
// time_point.
//
// The from_time_t method takes a number of seconds since the Unix epoch,
// which is 1970-01-01 00:00:00.  The difference between the two epochs is
// 25569 days, and there are 86400 seconds per day.  The product of these two
// values would overflow a 32-bit int, so the ll literal suffix is used to
// prevent that from happening.  Since SCDateTime epoch is before Unix epoch,
// the offset from the Unix epoch is negative.
static const auto SCDATETIME_EPOCH_SYSTEM_CLOCK
	= std::chrono::system_clock::from_time_t(-25569ll * 86400ll);
#endif

// Date-time to string constants
static constexpr int FLAG_DT_YEAR                              = 0x00000001;
static constexpr int FLAG_DT_MONTH                             = 0x00000002;
static constexpr int FLAG_DT_DAY                               = 0x00000004;
static constexpr int FLAG_DT_HOUR                              = 0x00000008;
static constexpr int FLAG_DT_MINUTE                            = 0x00000010;
static constexpr int FLAG_DT_SECOND                            = 0x00000020;
static constexpr int FLAG_DT_PLUS_WITH_TIME                    = 0x00000040;
static constexpr int FLAG_DT_NO_ZERO_PADDING_FOR_DATE          = 0x00000080;
static constexpr int FLAG_DT_HIDE_SECONDS_IF_ZERO              = 0x00000100;
static constexpr int FLAG_DT_NO_HOUR_PADDING                   = 0x00000200;
static constexpr int FLAG_DT_MILLISECOND                       = 0x00000400;
static constexpr int FLAG_DT_COMPACT_DATE                      = 0x00000800;  // DDMonYY
static constexpr int FLAG_DT_MILLISECOND_OPT                   = 0x00001000;
static constexpr int FLAG_DT_WEEKDAY                           = 0x00002000;
static constexpr int FLAG_DT_SINGLE_SPACE                      = 0x00004000;
static constexpr int FLAG_DT_DATE_TIME_AS_TIME_DURATION_FORMAT = 0x00008000;
static constexpr int FLAG_DT_MICROSECOND                       = 0x00010000;
static constexpr int FLAG_DT_AM_PM                             = 0x00020000;

static constexpr int FLAG_DT_COMPLETE_DATE
	= FLAG_DT_YEAR | FLAG_DT_MONTH | FLAG_DT_DAY;

static constexpr int FLAG_DT_COMPLETE_TIME
	= FLAG_DT_HOUR | FLAG_DT_MINUTE | FLAG_DT_SECOND;

static constexpr int FLAG_DT_COMPLETE_TIME_MS
	= FLAG_DT_COMPLETE_TIME | FLAG_DT_MILLISECOND;

static constexpr int FLAG_DT_COMPLETE_TIME_US
	= FLAG_DT_COMPLETE_TIME | FLAG_DT_MICROSECOND;

static constexpr int FLAG_DT_COMPLETE_DATETIME
	= FLAG_DT_COMPLETE_DATE | FLAG_DT_COMPLETE_TIME;

static constexpr int FLAG_DT_COMPLETE_DATETIME_MS
	= FLAG_DT_COMPLETE_DATE | FLAG_DT_COMPLETE_TIME_MS;

static constexpr int FLAG_DT_COMPLETE_DATETIME_US
	= FLAG_DT_COMPLETE_DATE | FLAG_DT_COMPLETE_TIME_US;

/*==========================================================================*/
inline int DaysSince1Jan0AtYearBeginning(const int Year)
{
	return Year * 365 + Year / 4 - Year / 100 + Year / 400;
}

static const int DAYS_BEFORE_UNIX_EPOCH = DaysSince1Jan0AtYearBeginning(1970) + 1;	// 1970-01-01
static const int DAYS_BEFORE_SC_EPOCH = DaysSince1Jan0AtYearBeginning(1900) - 1;	// 1899-12-30

/*****************************************************************************
// SCDateTime

The SCDateTime object wraps a single 8-byte integer value
representing a complete date and time in form of a number of microseconds
elapsed from the SC epoch, 30 December 1899 00:00:00.

Comparison operators on this class are designed to compare date-time values
(including doubles) within half a second.  For best results, at least one of
the date-time values should be as close to the exact second as possible,
meaning avoid any milliseconds.
----------------------------------------------------------------------------*/

class SCDateTime
{
	//--- Public Static Methods -----------------------------------------------------
	public:
		static inline int64_t ApplyToRound(const int64_t Value, const int64_t Step);
		static inline double ApplyToRoundDouble(const double Value, const double Step = 0.5);
		static inline int64_t ApplyToRoundOnMillisecond(const int64_t DateTime);
		static inline int64_t ApplyToRoundOnSecond(const int64_t DateTime);
		static inline bool IsUnsetAsDouble(const double DateTime);
		static inline bool IsUnset(const int64_t DateTime);
		static inline int GetHourOfTime(int Time);
		static inline int GetMinuteOfTime(int Time);
		static inline int GetSecondOfTime(int Time);
		static inline void GetTimeToHMS(int Time, int& Hour, int& Minute, int& Second);
		static inline int HMSTimeWithValidation(int Hour, int Minute, int Second);
		static inline int HMSToTime(int Hour, int Minute, int Second);
		static inline void DateToYMD(int Date, int& Year, int& Month, int& Day);
		static inline int YMDToDate(int Year, int Month, int Day);
		static inline void DateTimeAsDoubleToYMDHMS(double DateTime, int& Year, int& Month, int& Day, int& Hour, int& Minute, int& Second);
		static inline void DateTimeToYMDHMS(int64_t DateTime, int& Year, int& Month, int& Day, int& Hour, int& Minute, int& Second);
		static inline void DateTimeToYMDHMSmS(const int64_t DateTime, int& Year, int& Month, int& Day, int& Hour, int& Minute, int& Second, int& MillisecondOrMicrosecond, const bool GetMicroseconds = false);
		static inline int64_t GetYMDHMSToDateTime(int Year, int Month, int Day, int Hour, int Minute, int Second);
		static inline int64_t YMDHMSmSToDateTime(int Year, int Month, int Day, int Hour, int Minute, int Second, int Millisecond);
		static inline int64_t GetHMSmSToDateTime(int Hour, int Minute, int Second, int Millisecond);
		static inline int64_t UNIXTimeWithMillisecondsToSCDateTimeUNIX(double UnixTimeWithMilliseconds);
		static inline double UNIXTimeWithMillisecondsToSCDateTime(double UnixTimeWithMilliseconds);
		static inline int64_t UNIXTimeToSCDateTimeUNIX(time_t UnixTime);
		static inline double UNIXTimeToSCDateTimeAsDouble(time_t UnixTime);
		static inline double SCTimeInMicrosecondsToSCDateTimeAsDouble(const int64_t SCDateTimeInMicroseconds);
		static inline int64_t SCDateTimeDoubleToSCDateTime(const double DateTime);
		static inline double SCDateTimeToFloatUNIXTime(double DateTimeDouble);
		static inline time_t SCDateTimeAsDoubleToUNIXTime(double DateTimeDouble);
		static inline int DaysInDateSpanNotIncludingWeekends(int FirstDate, int LastDate);
		static inline int GetDaysInMonth(int Month, int Year);
		static inline bool IsLeapYear(int Year);
		static inline bool IsBusinessDay(int Date);
		static inline bool IsWeekend(double DateTime, bool UseSaturdayData);
		static inline bool IsWeekend(double DateTime);
		static inline bool IsWeekend(int Date);
		static inline bool IsSunday(double DateTime);
		static inline bool IsSunday(int Date);
		static inline bool IsSaturday(double DateTime);
		static inline bool IsSaturday(int Date);
		static inline DayOfWeekEnum GetDayOfWeekFromShortName(const char* ShortName);
		static inline DayOfWeekEnum GetDayOfWeekFromFullName(const char* FullName);
		static inline DayOfWeekEnum GetDayOfWeekFromInt(int DayOfWeek);
		static inline const char* GetTwoCharNameForDayOfWeek(int DayOfWeek);
		static inline const char* GetShortNameForDayOfWeek(int DayOfWeek);
		static inline const char* GetFullNameForDayOfWeek(int DayOfWeek);
		static inline bool IsValidFuturesMonthCode(char MonthCode);
		static inline int GetMonthFromFuturesCode(char MonthCode);
		static inline int GetMonthFromShortName(const char* ShortName);
		static inline const char* GetShortNameForMonth(int Month);
		static inline const char* GetFullNameForMonth(int Month);
		static inline DayOfWeekMondayBasedEnum GetDayOfWeekMondayBased(int Date);
		static inline DayOfWeekEnum GetDayOfWeekFromDouble(double DateTime);
		static inline DayOfWeekEnum GetDayOfWeek(int Date);
		static inline int64_t GetCombinedDateTimeInMicroseconds(int Date, int Time);
		static inline double GetDateTimeAsDouble(int Date, int Time);
		static inline int GetMillisecondsPartFromDouble(double DateTimeDouble);
		static inline int GetMillisecondsPart(const int64_t DateTime);
		static inline int GetSecondsPartFromDouble(double DateTimeDouble);
		static inline int GetSecondsPart(const int64_t DateTime);
		static inline int GetTimePartMillisecondsFromDouble(double DateTimeDouble);
		static inline int GetTimePartInSeconds(const int64_t DateTime);
		static inline int GetDatePartFromDouble(double DateTimeDouble);
		static inline int GetDatePart(const int64_t DateTime);
		static inline int GetTimePartFromDouble(double DateTimeDouble);
		static inline int GetTimePart(const int64_t DateTimeDouble);
		static inline int GetDatePartRoundedSecondFromDouble(double DateTimeDouble);
		static inline int GetDatePartRoundedSecond(const int64_t DateTime);
		static inline int64_t RoundToNearestMillisecond(const int64_t DateTime);
		static inline int64_t GetMinimumDatePartInMicroseconds();
		static inline int64_t GetMaximumDatePartInMicroseconds();

	private:
		int64_t m_dt;  // microseconds

	public:
		SCDateTime();
		#ifdef SCDATETIME_SUPPORT_CHRONO
		template<typename t_Rep, typename t_Period>
			SCDateTime(const std::chrono::duration<t_Rep, t_Period> Duration);
		SCDateTime(const std::chrono::system_clock::time_point TimePoint);
		#endif

		//The integer portion of this double is the number of days since the epoch. The fractional portion of this double is the time, where 1 represents 1 day. And .5 is half a day. This is true of any  representation of a Date-Time value in this class which uses the double data type.
		SCDateTime(double DateTime);

		SCDateTime(const SCDateTime& DateTime);
		SCDateTime(int Date, int TimeInSeconds);
		SCDateTime(int Hour, int Minute, int Second, int Millisecond);
		SCDateTime(int Year, int Month, int Day, int Hour, int Minute, int Second);
		SCDateTime(int Year, int Month, int Day, int Hour, int Minute, int Second, int Millisecond);

		void ValidateAsCorrectDateTime();

		const SCDateTime& operator = (const SCDateTime& DateTime);
		const SCDateTime& operator += (const SCDateTime& DateTime);
		const SCDateTime& operator -= (const SCDateTime& DateTime);

		bool operator == (const SCDateTime& DateTime) const;
		bool operator != (const SCDateTime& DateTime) const;
		bool operator < (const SCDateTime& DateTime) const;
		bool operator <= (const SCDateTime& DateTime) const;
		bool operator > (const SCDateTime& DateTime) const;
		bool operator >= (const SCDateTime& DateTime) const;

		#ifdef SCDATETIME_SUPPORT_CHRONO
		operator std::chrono::system_clock::time_point() const;
		#endif

		void Clear();
		void SetToMaximum();
		bool IsMaximum() const;
		bool IsUnset() const;
		bool IsDateSet() const;
		bool IsTimeAtMidnight() const;
		void ClearDate();
		void SetAsNegative();
		int GetDate() const;
		int GetDateMS() const;
		int GetDateUS() const;
		SCDateTime GetDateAsSCDateTime() const;
		int GetDays() const;

		int GetTime() const;
		int GetTimeInSeconds() const;
		int GetTimeInMilliseconds() const;
		int GetTimeInSecondsWithoutMilliseconds() const;

		SCDateTime GetTimeAsSCDateTime() const;
		SCDateTime GetTimeAsSCDateTimeMS() const;
		double GetTimeAsDouble() const;

		SCDateTime GetDateTimeRoundedToSeconds() const;

		void GetDateYMD(int& Year, int& Month, int& Day) const;
		void GetTimeHMS(int& Hour, int& Minute, int& Second) const;
		void GetDateTimeYMDHMS(int& Year, int& Month, int& Day, int& Hour, int& Minute, int& Second) const;
		void GetDateTimeYMDHMS_MS(int& Year, int& Month, int& Day, int& Hour, int& Minute, int& Second, int& Millisecond) const;
		void GetDateTimeYMDHMS_US(int& Year, int& Month, int& Day, int& Hour, int& Minute, int& Second, int& Microsecond) const;
		int GetYear() const;
		int GetMonth() const;
		int GetDay() const;
		int GetHour() const;
		int GetMinute() const;
		int GetSecond() const;
		int GetMicrosecond() const;
		int GetMillisecond() const;
		int GetDayOfWeek() const;
		const char * GetDayOfWeekString() const;
		int GetDayOfWeekMondayBased() const;
		int GetQuarterNumber() const;
		SCDateTime& SetToPriorSundayForDateTime(const SCDateTime& OriginalDateTime);

		// Note: These truncate to the containing unit.
		std::int64_t AsMicrosecondsSinceBaseDate() const;
		std::int64_t AsMillisecondsSinceBaseDate() const;
		std::int64_t AsSecondsSinceBaseDate() const;

		// Note: These round to the nearest unit.
		std::int64_t GetMillisecondsSinceBaseDate() const;
		std::int64_t GetSecondsSinceBaseDate() const;
		int GetMinutesSinceBaseDate() const;
		int GetHoursSinceBaseDate() const;
		int GetDaysSinceBaseDate() const;
		int GetWeeksSinceBaseDate() const;
		int GetYearsSinceBaseDate() const;

		double GetFloatMillisecondsSinceBaseDate() const;
		double GetFloatSecondsSinceBaseDate() const;
		double GetFloatMinutesSinceBaseDate() const;
		double GetFloatHoursSinceBaseDate() const;
		double GetFloatDaysSinceBaseDate() const;
		double GetFloatWeeksSinceBaseDate() const;
		double GetFloatYearsSinceBaseDate() const;

		int GetDateDifferenceInDays(const SCDateTime& DateTime) const;

		bool IsNegative() const;

		SCDateTime GetAbsoluteValue() const;
		double GetAsDouble() const;

		bool IsWeekend(const bool UseSaturdayData = false) const;
		bool IsSaturday() const;
		bool IsSunday() const;
		bool IsMonday() const;
		bool IsGivenTimeWithinGivenTimeRange(const SCDateTime& DateTimeToCompareTo, const SCDateTime& TimeWithin);

		int GetBusinessDaysBetweenDates(const SCDateTime& FutureDate) const;
		bool IsSameDate(const SCDateTime& DateTime) const;

		bool IsSameTimeToHour(const SCDateTime& DateTime) const;
		bool IsSameTimeToMinute(const SCDateTime& DateTime) const;
		bool IsSameTimeToSecond(const SCDateTime& DateTime) const;
		bool IsSameTimeToMillisecond(const SCDateTime& DateTime) const;

		void RoundDateTimeDownToMinute();
		void RoundDateTimeDownToSecond();
		void RoundDateTimeDownToMillisecond();
		void RoundToNearestSecond();
		void RoundToNearestMillisecond();
		SCDateTime& SetDateTimeAsDouble(double DateTime);
		SCDateTime& SetDateTime(int Date, int Time);
		SCDateTime& SetDate(int Date);
		SCDateTime& SetDate(const SCDateTime& Date);
		SCDateTime& SetTime(int Time);
		SCDateTime& SetTimeToMaximum();
		SCDateTime& SetTimeFromSCDateTime(const SCDateTime& Time);
		SCDateTime& SetDateYMD(int Year, int Month, int Day);
		SCDateTime& SetTimeHMS(int Hour, int Minute, int Second);
		SCDateTime& SetTimeHMS_MS(int Hour, int Minute, int Second, int Millisecond);
		SCDateTime& SetTimeHMS_US(int Hour, int Minute, int Second, int Microsecond);
		SCDateTime& SetDateTimeYMDHMS(int Year, int Month, int Day, int Hour, int Minute, int Second);
		SCDateTime& SetDateTimeYMDHMS_MS(int Year, int Month, int Day, int Hour, int Minute, int Second, int Millisecond);
		SCDateTime& SetDateTimeYMDHMS_US(int Year, int Month, int Day, int Hour, int Minute, int Second, int Microsecond);
		SCDateTime& SetFromUNIXTimeInSeconds(time_t UNIXTime);
		SCDateTime& SetUNIXTimeWithMilliseconds(double UNIXTime);

		SCDateTime& AddMicroseconds(int64_t Microseconds);
		SCDateTime& SubtractMicroseconds(int Microseconds);
		SCDateTime& AddMilliseconds(int Milliseconds);
		SCDateTime& SubtractMilliseconds(int Milliseconds);
		SCDateTime& AddSeconds(int Seconds);
		SCDateTime& SubtractSeconds(int Seconds);
		SCDateTime& AddMinutes(int Minutes);
		SCDateTime& SubtractMinutes(int Minutes);
		SCDateTime& AddHours(int Hours);
		SCDateTime& SubtractHours(int Hours);

		SCDateTime& AddDays(int Days);
		SCDateTime& SubtractDays(int Days);
		SCDateTime& AddYears(int Years);
		SCDateTime& SubtractYears(int Years);
		SCDateTime& SetDayToLastDayInMonth();
		SCDateTime& SetDateToFirstDayInPriorMonth();
		SCDateTime& MultiplyTime(double Multiplier);

		time_t ToUNIXTime() const;
		double ToFloatUNIXTime() const;
		int64_t ToUNIXTimeInMilliseconds() const;
		int64_t ToUNIXTimeInMicroseconds() const;
		double ToUNIXTimeWithMillisecondsFraction() const;
		double ToUNIXTimeWithMicrosecondsFraction() const;

		void SetFromUNIXTimeMilliseconds(int64_t UNIXTimeMilliseconds);
		void SetFromUNIXTimeMicroseconds(int64_t UNIXTimeMicroseconds);
		void SetFromUnixTimeInDays(const int Days);
		void SetFromUNIXTimeMillisecondsFraction(const double UNIXTimeMillisecondsFraction);
		void SetFromUNIXTimeMicrosecondsFraction(const double UNIXTimeMillisecondsFraction);

		static SCDateTime GetMinimumDate();
		static SCDateTime GetMaximumDate();
		static SCDateTime FromDouble(const double DateTimeAsDouble);

		static inline SCDateTime YEARS(const int Years)
		{
			return SCDateTime::MICROSECONDS(static_cast<int64_t>(Years * 365.25 * MICROSECONDS_PER_DAY));
		}

		static inline SCDateTime WEEKS(const int Weeks)
		{
			return DAYS(Weeks * DAYS_PER_WEEK);
		}

		static inline SCDateTime DAYS(const int Days)
		{
			SCDateTime DT;
			DT.GetInternalDateTime() = Days * MICROSECONDS_PER_DAY;

			return DT;
		}

		static inline SCDateTime DAYS_Fraction(const double Days)
		{
			SCDateTime DT;
			DT.GetInternalDateTime() = SCDateTimeDoubleToSCDateTime(Days);

			return DT;
		}

		static inline SCDateTime HOURS(const int Hours)
		{
			SCDateTime DT;
			DT.GetInternalDateTime() = Hours * MICROSECONDS_PER_HOUR;

			return DT;
		}

		static inline SCDateTime MINUTES(const int Minutes)
		{
			SCDateTime DT;
			DT.GetInternalDateTime() = Minutes * MICROSECONDS_PER_MINUTE;

			return DT;
		}

		static inline SCDateTime SECONDS(const int Seconds)
		{
			SCDateTime DT;
			DT.GetInternalDateTime() = Seconds * MICROSECONDS_PER_SECOND;

			return DT;
		}

		static inline SCDateTime SECONDS_Fraction(const double Seconds)
		{
			return SCDateTime::MICROSECONDS(static_cast<int64_t>(ApplyToRoundDouble(Seconds * MICROSECONDS_PER_SECOND)));
		}

		static inline SCDateTime MILLISECONDS(const int64_t Milliseconds)
		{
			SCDateTime DT;
			DT.GetInternalDateTime() = Milliseconds * MICROSECONDS_PER_MILLISECOND;

			return DT;
		}

		static inline SCDateTime MICROSECONDS(const int64_t Microseconds)
		{
			SCDateTime DT;
			DT.GetInternalDateTime() = Microseconds;

			return DT;
		}

		static inline SCDateTime NANOSECONDS(const int64_t Nanoseconds)
		{
			SCDateTime DT;
			DT.GetInternalDateTime() = Nanoseconds / 1000;

			return DT;
		}

	protected:

		inline int64_t& GetInternalDateTime() 
		{ 
			return m_dt; 
		}


	public:
		inline int64_t GetInternalDateTime() const
		{
			return m_dt;
		}

		inline void SetInternalDateTime(int64_t InternalDateTimeValue)
		{
			m_dt = InternalDateTimeValue;
		}
};

typedef SCDateTime SCDateTimeMS;

/****************************************************************************/
// c_SCDateTime

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int64_t SCDateTime::ApplyToRound(const int64_t Value, const int64_t Step)
{
	if (Value < 0)
		return Value - Step;
	else
		return Value + Step;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline double SCDateTime::ApplyToRoundDouble(const double Value, const double Step)
{
	if (Value < 0)
		return Value - Step;
	else
		return Value + Step;
}

/*============================================================================
	Static

	Add 500 microseconds to the given DateTime value.
----------------------------------------------------------------------------*/
inline int64_t SCDateTime::ApplyToRoundOnMillisecond(const int64_t DateTime)
{
	return ApplyToRound(DateTime, MICROSECONDS_PER_MILLISECOND / 2);
}

/*============================================================================
	Static

	Add 500 milliseconds to the given DateTime value.
----------------------------------------------------------------------------*/
inline int64_t SCDateTime::ApplyToRoundOnSecond(const int64_t DateTime)
{
	return ApplyToRound(DateTime, MICROSECONDS_PER_SECOND / 2);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsUnsetAsDouble(const double DateTime)
{
	return DateTime == DATETIME_UNSET_DOUBLE;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsUnset(const int64_t DateTime)
{
	return DateTime == DATETIME_UNSET;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int SCDateTime::GetHourOfTime(int Time)
{
	return (Time / SECONDS_PER_HOUR) % HOURS_PER_DAY;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int SCDateTime::GetMinuteOfTime(int Time)
{
	return (Time / SECONDS_PER_MINUTE) % MINUTES_PER_HOUR;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int SCDateTime::GetSecondOfTime(int Time)
{
	return Time % SECONDS_PER_MINUTE;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline void SCDateTime::GetTimeToHMS(int Time, int& Hour, int& Minute, int& Second)
{
	Hour = GetHourOfTime(Time);
	Minute = GetMinuteOfTime(Time);
	Second = GetSecondOfTime(Time);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int SCDateTime::HMSTimeWithValidation(int Hour, int Minute, int Second)
{
	if (Hour < 0 || Hour > 23 || Minute < 0 || Minute > 59 || Second < 0 || Second > 59)
		return 0;

	return HMSToTime(Hour, Minute, Second);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int SCDateTime::HMSToTime(int Hour, int Minute, int Second)
{
	return (Hour * SECONDS_PER_HOUR + Minute * SECONDS_PER_MINUTE + Second);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline void SCDateTime::DateToYMD(int Date, int& Year, int& Month, int& Day)
{
	int Hour = 0, Minute = 0, Second = 0, Millisecond = -1;
	DateTimeToYMDHMSmS(Date * MICROSECONDS_PER_DAY, Year, Month, Day, Hour, Minute, Second, Millisecond);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int SCDateTime::YMDToDate(int Year, int Month, int Day)
{
	return static_cast<int>(YMDHMSmSToDateTime(Year, Month, Day, 0, 0, 0, 0) / MICROSECONDS_PER_DAY);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline void SCDateTime::DateTimeAsDoubleToYMDHMS(double DateTime, int& Year, int& Month, int& Day, int& Hour, int& Minute, int& Second)
{
	int Millisecond = -1;
	DateTimeToYMDHMSmS(SCDateTimeDoubleToSCDateTime(DateTime), Year, Month, Day, Hour, Minute, Second, Millisecond);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline void SCDateTime::DateTimeToYMDHMS(int64_t DateTime, int& Year, int& Month, int& Day, int& Hour, int& Minute, int& Second)
{
	int Millisecond = -1;
	DateTimeToYMDHMSmS(DateTime, Year, Month, Day, Hour, Minute, Second, Millisecond);
}

/*============================================================================
	Static
	This function is thread safe.

	Month is 1 through 12
----------------------------------------------------------------------------*/
inline void SCDateTime::DateTimeToYMDHMSmS(const int64_t DateTime, int& Year, int& Month, int& Day, int& Hour, int& Minute, int& Second, int& MillisecondOrMicrosecond, const bool GetMicroseconds)
{
	Year = Month = Day = Hour = Minute = Second = 0;

	int n400Years = 0;	// Number of 400 year increments since 1/1/0
	int n400Century = 0;// Century within 400 year block (0,1,2 or 3)
	int n4Years = 0;	// Number of 4 year increments since 1/1/0
	int n4Day = 0;		// Day within 4 year block
	//  (0 is 1/1/yr1, 1460 is 12/31/yr4)
	int n4Yr = 0;		// Year within 4 year block (0,1,2 or 3)
	int bLeap4 = 1;		// TRUE if 4 year block includes leap year

	int64_t TempDateTime = DateTime; // temporary serial date

	if (DateTime != DATETIME_UNSET)
	{
		// If resolving for second fractions
		if (MillisecondOrMicrosecond != -1)
		{
			// DateTime is rounded to microsecond by default
			if (!GetMicroseconds)
			{
				// Round to the millisecond.  
				TempDateTime = ApplyToRoundOnMillisecond(DateTime);
			}
		}
		else
		{
			// Round to the second
			TempDateTime = ApplyToRoundOnSecond(DateTime);
		}
	}

	MillisecondOrMicrosecond = 0;

	// Number of whole days from 30 December 1899
	const int nAllDays = static_cast<int>(TempDateTime / MICROSECONDS_PER_DAY);

	int nDaysAbsolute = nAllDays + DAYS_BEFORE_SC_EPOCH;	// Add days from 1/1/0 to 12/30/1899

	TempDateTime = abs(TempDateTime);

	// This calculates the time component in microseconds as an integer
	int64_t Time = TempDateTime % MICROSECONDS_PER_DAY;

	const int NumberOfDaysin400Years = DaysSince1Jan0AtYearBeginning(400);

	// Leap years every 4 yrs except centuries not multiples of 400.
	n400Years = nDaysAbsolute / NumberOfDaysin400Years;

	// Set nDaysAbsolute to day within 400-year block
	nDaysAbsolute %= NumberOfDaysin400Years;

	// -1 because first century has extra day
	n400Century = ((nDaysAbsolute - 1) / 36524);

	// Non-leap century
	if (n400Century != 0)
	{
		// Set nDaysAbsolute to day within century
		nDaysAbsolute = (nDaysAbsolute - 1) % 36524;

		// +1 because 1st 4 year increment has 1460 days
		n4Years = ((nDaysAbsolute + 1) / 1461);

		if (n4Years != 0)
			n4Day = ((nDaysAbsolute + 1) % 1461);
		else
		{
			bLeap4 = 0;
			n4Day = nDaysAbsolute;
		}
	}
	else
	{
		// Leap century - not special case!
		n4Years = nDaysAbsolute / 1461;
		n4Day = nDaysAbsolute % 1461;
	}

	if (bLeap4)
	{
		// -1 because first year has 366 days
		n4Yr = (n4Day - 1) / 365;

		if (n4Yr != 0)
			n4Day = (n4Day - 1) % 365;
	}
	else
	{
		n4Yr = n4Day / 365;
		n4Day %= 365;
	}

	// n4Day is now 0-based day of year. Save 1-based day of year, year number
	Year = n400Years * 400 + n400Century * 100 + n4Years * 4 + n4Yr;

	do
	{
		// Handle leap year: before, on, and after Feb. 29.
		if (n4Yr == 0 && bLeap4)
		{
			// Leap Year
			if (n4Day == 59)
			{
				/* Feb. 29 */
				Month = 2;
				Day = 29;

				break;
			}

			// Pretend it's not a leap year for month/day comp.
			if (n4Day >= 60)
				--n4Day;
		}

		// Make n4DaY a 1-based day of non-leap year and compute
		//  month/day for everything but Feb. 29.
		++n4Day;

		// Month number always >= n/32, so save some loop time */
		for (Month = (n4Day >> 5) + 1;
			n4Day > DAYS_IN_YEAR_AT_MONTH_END[Month]; Month++);

		Day = (n4Day - DAYS_IN_YEAR_AT_MONTH_END[Month - 1]);
	} while (false);

	if (Time != 0)
	{
		Hour = static_cast<int>(Time / MICROSECONDS_PER_HOUR);
		Time -= Hour * MICROSECONDS_PER_HOUR;
		Minute = static_cast<int>(Time / MICROSECONDS_PER_MINUTE);
		Time -= Minute * MICROSECONDS_PER_MINUTE;
		Second = static_cast<int>(Time / MICROSECONDS_PER_SECOND);
		Time -= Second * MICROSECONDS_PER_SECOND;

		if (GetMicroseconds)
			MillisecondOrMicrosecond = static_cast<int>(Time);
		else
			MillisecondOrMicrosecond = static_cast<int>(Time / MICROSECONDS_PER_MILLISECOND);
	}
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int64_t SCDateTime::GetYMDHMSToDateTime(int Year, int Month, int Day, int Hour, int Minute, int Second)
{
	return YMDHMSmSToDateTime(Year, Month, Day, Hour, Minute, Second, 0);
}

/*============================================================================
	Static

	This function expects one based values for Month and Day.
----------------------------------------------------------------------------*/
inline int64_t SCDateTime::YMDHMSmSToDateTime(int Year, int Month, int Day, int Hour, int Minute, int Second, int Millisecond)
{
	// Validate year and month (ignore day of week)
	if (Year > 9999 || Year < -9999 || Month < 1 || Month > 12)
		return DATETIME_UNSET;

	//  Check for leap year and set the number of days in the month
	const bool bLeapYear = IsLeapYear(Year);

	const int nDaysInMonth
		= DAYS_IN_YEAR_AT_MONTH_END[Month] - DAYS_IN_YEAR_AT_MONTH_END[Month - 1]
		+ ((bLeapYear && Day == 29 && Month == 2) ? 1 : 0);

	// Finish validating the date
	if (Day < 1 || Day > nDaysInMonth)
	{
		return DATETIME_UNSET;
	}

	//It is a valid date; make Jan 1, 1AD be 1
	int nDate = DaysSince1Jan0AtYearBeginning(Year)
		+ DAYS_IN_YEAR_AT_MONTH_END[Month - 1]
		+ Day;

	//  If leap year and it's before March, subtract 1:
	if (Month <= 2 && bLeapYear)
		--nDate;

	//  Offset so that 12/30/1899 is 0
	nDate -= DAYS_BEFORE_SC_EPOCH;

	const int64_t Time = GetHMSmSToDateTime(Hour, Minute, Second, Millisecond);

	return nDate * MICROSECONDS_PER_DAY + ((nDate >= 0) ? Time : -Time);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int64_t SCDateTime::GetHMSmSToDateTime(int Hour, int Minute, int Second, int Millisecond)
{
	return Hour * MICROSECONDS_PER_HOUR
		+ Minute * MICROSECONDS_PER_MINUTE
		+ Second * MICROSECONDS_PER_SECOND
		+ Millisecond * MICROSECONDS_PER_MILLISECOND;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int64_t SCDateTime::UNIXTimeWithMillisecondsToSCDateTimeUNIX(double UnixTimeWithMilliseconds)
{
	if (UnixTimeWithMilliseconds == 0.0)
		return DATETIME_UNSET;

	return static_cast<int64_t>(ApplyToRoundDouble(UnixTimeWithMilliseconds * MICROSECONDS_PER_SECOND)) + SCDATETIME_UNIX_EPOCH_DATE * MICROSECONDS_PER_DAY;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline double SCDateTime::UNIXTimeWithMillisecondsToSCDateTime(double UnixTimeWithMilliseconds)
{
	if (UnixTimeWithMilliseconds == 0.0)
		return DATETIME_UNSET_DOUBLE;

	return UnixTimeWithMilliseconds / SECONDS_PER_DAY + SCDATETIME_UNIX_EPOCH;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int64_t SCDateTime::UNIXTimeToSCDateTimeUNIX(time_t UnixTime)
{
	if (UnixTime == 0)
		return DATETIME_UNSET;

	return UnixTime * MICROSECONDS_PER_SECOND + SCDATETIME_UNIX_EPOCH_DATE * MICROSECONDS_PER_DAY;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline double SCDateTime::UNIXTimeToSCDateTimeAsDouble(time_t UnixTime)
{
	if (UnixTime == 0)
		return DATETIME_UNSET_DOUBLE;

	return static_cast<double>(UnixTime) / SECONDS_PER_DAY
		+ SCDATETIME_UNIX_EPOCH;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline double SCDateTime::SCTimeInMicrosecondsToSCDateTimeAsDouble(const int64_t SCDateTimeInMicroseconds)
{
	return double(SCDateTimeInMicroseconds) / MICROSECONDS_PER_DAY;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int64_t SCDateTime::SCDateTimeDoubleToSCDateTime(const double DateTime)
{
	if (IsUnsetAsDouble(DateTime))
		return DATETIME_UNSET;

	return static_cast<int64_t>(ApplyToRoundDouble(DateTime * MICROSECONDS_PER_DAY));
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline double SCDateTime::SCDateTimeToFloatUNIXTime(double DateTimeDouble)
{
	if (IsUnsetAsDouble(DateTimeDouble))
		return DATETIME_UNSET_DOUBLE;

	return ((DateTimeDouble - SCDATETIME_UNIX_EPOCH) * SECONDS_PER_DAY);
}

/*============================================================================
	Static

	SCDateTime values are the same as Excel DateTime values.  These are
	stored as a floating point value (double) representing the number of days
	since 1899-12-30 00:00:00.  (Time is represented as a fraction of a day.)
	Unix-style timestamps are stored as integer values representing the
	number of seconds since 1970-01-01 00:00:00.  These two functions are
	used to convert from one to the other.
----------------------------------------------------------------------------*/
inline time_t SCDateTime::SCDateTimeAsDoubleToUNIXTime(double DateTimeDouble)
{
	if (IsUnsetAsDouble(DateTimeDouble))
		return 0;

	return static_cast<time_t>
		( ApplyToRoundDouble((DateTimeDouble - SCDATETIME_UNIX_EPOCH) * SECONDS_PER_DAY)
		);
}

/*============================================================================
	Static

	This function returns the number of weekdays within the given date span,
	including both the FirstDate and the LastDate.  Neither Saturdays nor
	Sundays are counted.
----------------------------------------------------------------------------*/
inline int SCDateTime::DaysInDateSpanNotIncludingWeekends(int FirstDate, int LastDate)
{
	if (FirstDate > LastDate)
	{
		// Swap the dates
		const int EarlierDate = LastDate;
		LastDate = FirstDate;
		FirstDate = EarlierDate;
	}

	const int SpanDifference = LastDate - FirstDate;
	const int FirstDayOfWeek = GetDayOfWeek(FirstDate);
	const int SundayBasedSpan = SpanDifference + FirstDayOfWeek;

	int NumSaturdays;
	if (SundayBasedSpan - SATURDAY < 0)
		NumSaturdays = 0;
	else
		NumSaturdays = (SundayBasedSpan - SATURDAY) / DAYS_PER_WEEK + 1;

	int NumSundays = SundayBasedSpan / DAYS_PER_WEEK;
	if (FirstDayOfWeek == SUNDAY)
		++NumSundays;

	return SpanDifference + 1 - NumSaturdays - NumSundays;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int SCDateTime::GetDaysInMonth(int Month, int Year)
{
	if (Month < JANUARY || Month > DECEMBER)
		return 0;

	if (Month == FEBRUARY && IsLeapYear(Year))
		return DAYS_IN_MONTH[Month] + 1;
	else
		return DAYS_IN_MONTH[Month];
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsLeapYear(int Year)
{
	return ((Year & 3) == 0) && ((Year % 100) != 0 || (Year % 400) == 0);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsBusinessDay(int Date)
{
	return !IsWeekend(Date);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsWeekend(double DateTime, bool UseSaturdayData)
{
	const int DayOfWeek = GetDayOfWeekFromDouble(DateTime);

	return (DayOfWeek == SUNDAY || (!UseSaturdayData && DayOfWeek == SATURDAY));
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsWeekend(double DateTime)
{
	const int DayOfWeek = GetDayOfWeekFromDouble(DateTime);

	return (DayOfWeek == SUNDAY || DayOfWeek == SATURDAY);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsWeekend(int Date)
{
	const int DayOfWeek = GetDayOfWeek(Date);

	return (DayOfWeek == SUNDAY || DayOfWeek == SATURDAY);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsSunday(double DateTime)
{
	return (GetDayOfWeekFromDouble(DateTime) == SUNDAY);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsSunday(int Date)
{
	return (GetDayOfWeek(Date) == SUNDAY);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsSaturday(double DateTime)
{
	return (GetDayOfWeekFromDouble(DateTime) == SATURDAY);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsSaturday(int Date)
{
	return (GetDayOfWeek(Date) == SATURDAY);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline DayOfWeekEnum SCDateTime::GetDayOfWeekFromShortName(const char* ShortName)
{
	if (ShortName == nullptr)
		return DAY_OF_WEEK_NOT_SET;

	for (int DayOfWeek = SUNDAY; DayOfWeek <= SATURDAY; ++DayOfWeek)
	{
#if _MSC_VER >= 1400
		if (_stricmp(ShortName, SHORT_NAME_FOR_DAY_OF_WEEK[DayOfWeek]) == 0)
#elif __linux__
		if (strcasecmp(ShortName, SHORT_NAME_FOR_DAY_OF_WEEK[DayOfWeek]) == 0)
#else
		if (stricmp(ShortName, SHORT_NAME_FOR_DAY_OF_WEEK[DayOfWeek]) == 0)
#endif
			return static_cast<DayOfWeekEnum>(DayOfWeek);
	}

	return DAY_OF_WEEK_NOT_SET;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline DayOfWeekEnum SCDateTime::GetDayOfWeekFromFullName(const char* FullName)
{
	if (FullName == nullptr)
		return DAY_OF_WEEK_NOT_SET;

	for (int DayOfWeek = SUNDAY; DayOfWeek <= SATURDAY; ++DayOfWeek)
	{
#if _MSC_VER >= 1400
		if (_stricmp(FullName, FULL_NAME_FOR_DAY_OF_WEEK[DayOfWeek]) == 0)
#elif __linux__
		if (strcasecmp(FullName, FULL_NAME_FOR_DAY_OF_WEEK[DayOfWeek]) == 0)
#else
		if (stricmp(FullName, FULL_NAME_FOR_DAY_OF_WEEK[DayOfWeek]) == 0)
#endif
			return static_cast<DayOfWeekEnum>(DayOfWeek);
	}

	return DAY_OF_WEEK_NOT_SET;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline DayOfWeekEnum SCDateTime::GetDayOfWeekFromInt(int DayOfWeek)
{
	if (DayOfWeek < SUNDAY || DayOfWeek > SATURDAY)
		return DAY_OF_WEEK_NOT_SET;

	return static_cast<DayOfWeekEnum>(DayOfWeek);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline const char* SCDateTime::GetTwoCharNameForDayOfWeek(int DayOfWeek)
{
	if (DayOfWeek < SUNDAY || DayOfWeek > SATURDAY)
		return "";

	return TWO_CHAR_NAME_FOR_DAY_OF_WEEK[DayOfWeek];
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline const char* SCDateTime::GetShortNameForDayOfWeek(int DayOfWeek)
{
	if (DayOfWeek < SUNDAY || DayOfWeek > SATURDAY)
		return "";

	return SHORT_NAME_FOR_DAY_OF_WEEK[DayOfWeek];
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline const char* SCDateTime::GetFullNameForDayOfWeek(int DayOfWeek)
{
	if (DayOfWeek < SUNDAY || DayOfWeek > SATURDAY)
		return "";

	return FULL_NAME_FOR_DAY_OF_WEEK[DayOfWeek];
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsValidFuturesMonthCode(char MonthCode)
{
	return (GetMonthFromFuturesCode(MonthCode) != 0);
}

/*============================================================================
	Static

	Returns the month (JANUARY-DECEMBER) for the given MonthCode.  Returns 0
	if the given MonthCode does not match any of the futures codes for months.
----------------------------------------------------------------------------*/
inline int SCDateTime::GetMonthFromFuturesCode(char MonthCode)
{
	static constexpr char MONTH_FROM_CODE[26] =
		{ 0, 0, 0, 0, 0          // A-E (invalid) 
		, 1, 2, 3, 0, 4          // F=Jan, G=Feb, H=Mar, I=invalid, J=Apr 
		, 5, 0, 6, 7, 0          // K=May, L=invalid, M=Jun, N=Jul, O=invalid 
		, 0, 8, 0, 0, 0          // P=invalid, Q=Aug, R=invalid, S=invalid, T=invalid 
		, 9,10, 0,11, 0          // U=Sep, V=Oct, W=invalid, X=Nov, Y=invalid
		,12                      // Z=Dec 
		};

	// Make uppercase
	if (MonthCode >= 'a' && MonthCode <= 'z')
		MonthCode += 'A' - 'a';

	if (MonthCode < 'A' || MonthCode > 'Z')
		return 0;

	return MONTH_FROM_CODE[MonthCode - 'A'];
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int SCDateTime::GetMonthFromShortName(const char* ShortName)
{
	if (ShortName == nullptr)
		return 0;

	for (int Month = JANUARY; Month <= DECEMBER; ++Month)
	{
#if _MSC_VER >= 1400
		if (_stricmp(ShortName, SHORT_NAME_FOR_MONTH[Month]) == 0)
#elif __linux__
		if (strcasecmp(ShortName, SHORT_NAME_FOR_MONTH[Month]) == 0)
#else
		if (stricmp(ShortName, SHORT_NAME_FOR_MONTH[Month]) == 0)
#endif
			return Month;
	}

	return 0;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline const char* SCDateTime::GetShortNameForMonth(int Month)
{
	if (Month < JANUARY || Month > DECEMBER)
		return SHORT_NAME_FOR_MONTH[0];

	return SHORT_NAME_FOR_MONTH[Month];
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline const char* SCDateTime::GetFullNameForMonth(int Month)
{
	if (Month < JANUARY || Month > DECEMBER)
		return FULL_NAME_FOR_MONTH[0];

	return FULL_NAME_FOR_MONTH[Month];
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline DayOfWeekMondayBasedEnum SCDateTime::GetDayOfWeekMondayBased(int Date)
{
	Date -= 2;
	Date %= DAYS_PER_WEEK;
	if (Date < 0)
		Date += DAYS_PER_WEEK;

	return static_cast<DayOfWeekMondayBasedEnum>(Date);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline DayOfWeekEnum SCDateTime::GetDayOfWeekFromDouble(double DateTime)
{
	return GetDayOfWeek(GetDatePartRoundedSecondFromDouble(DateTime));
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline DayOfWeekEnum SCDateTime::GetDayOfWeek(int Date)
{
	Date -= 1;
	Date %= DAYS_PER_WEEK;
	if (Date < 0)
		Date += DAYS_PER_WEEK;

	return static_cast<DayOfWeekEnum>(Date);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int64_t SCDateTime::GetCombinedDateTimeInMicroseconds(int Date, int Time)
{
	return Date * MICROSECONDS_PER_DAY + Time * MICROSECONDS_PER_SECOND;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline double SCDateTime::GetDateTimeAsDouble(int Date, int Time)
{
	return Date + Time / static_cast<double>(SECONDS_PER_DAY);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int SCDateTime::GetMillisecondsPartFromDouble(double DateTimeDouble)
{
	const int64_t DateTime = SCDateTimeDoubleToSCDateTime(DateTimeDouble);

	return GetMillisecondsPart(DateTime);
}

/*============================================================================
	Static

	Returns only the milliseconds part of the given DateTime, ignoring any
	date part or time part that is 1 second or greater.  The return value
	will be in the range [0..999].
----------------------------------------------------------------------------*/
inline int SCDateTime::GetMillisecondsPart(const int64_t DateTime)
{
	const int64_t MillisecondsPart
		= (DateTime / MICROSECONDS_PER_MILLISECOND)	% MILLISECONDS_PER_SECOND;

	return static_cast<int>(MillisecondsPart);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int SCDateTime::GetSecondsPartFromDouble(double DateTimeDouble)
{
	const int64_t DateTime = SCDateTimeDoubleToSCDateTime(DateTimeDouble);

	return GetSecondsPart(DateTime);
}

/*============================================================================
	Static

	Returns only the seconds part of the given DateTime, ignoring any
	date part or time part that is 1 minute or greater.  The return value
	will be in the range [0..59].  The given value is rounded to the nearest
	second.
----------------------------------------------------------------------------*/
inline int SCDateTime::GetSecondsPart(const int64_t DateTime)
{
	// Round to the nearest second
	const int64_t DateTimeAdjusted = ApplyToRoundOnSecond(DateTime);

	int SecondsPart
		= static_cast<int>
		((DateTimeAdjusted / MICROSECONDS_PER_SECOND)
			% SECONDS_PER_MINUTE
			);

	if (DateTime < 0)
		SecondsPart = -SecondsPart;

	return SecondsPart;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int SCDateTime::GetTimePartMillisecondsFromDouble(double DateTimeDouble)
{
	const int64_t DateTime = SCDateTimeDoubleToSCDateTime(DateTimeDouble);

	return GetTimePartInSeconds(DateTime);
}

/*============================================================================
	Static

	Returns only the time part (ignoring the date) of the given DateTime
	value as the number of seconds since midnight.  The return value will be
	in the range 0 to 86399. The microsecond component is discarded so that the
	value is truncated to the containing second.
----------------------------------------------------------------------------*/
inline int SCDateTime::GetTimePartInSeconds(const int64_t DateTime)
{
	int64_t TimeOnly = DateTime;
	TimeOnly %= MICROSECONDS_PER_DAY; // remove the date part
	int64_t TimeInSeconds = TimeOnly / MICROSECONDS_PER_SECOND;

	if (TimeInSeconds >= SECONDS_PER_DAY)
		TimeInSeconds = 0;

	return static_cast<int>(TimeInSeconds);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int SCDateTime::GetDatePartFromDouble(double DateTimeDouble)
{
	const int64_t DateTime = SCDateTimeDoubleToSCDateTime(DateTimeDouble);

	return GetDatePart(DateTime);
}

/*============================================================================
	Static

	Gets the date part of a SCDateTime.  Returns
	the number of days since EPOCH.
----------------------------------------------------------------------------*/
inline int SCDateTime::GetDatePart(const int64_t DateTime)
{
	return static_cast<int>(DateTime / MICROSECONDS_PER_DAY);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int SCDateTime::GetTimePartFromDouble(double DateTimeDouble)
{
	const int64_t DateTime = SCDateTimeDoubleToSCDateTime(DateTimeDouble);

	return GetTimePart(DateTime);
}

/*============================================================================
	Static

	Returns only the time part (ignoring the date) of the given DateTime
	value as the number of seconds since midnight.  The return value will be
	in the range [0..86399].  The given value is rounded to the nearest
	second.
----------------------------------------------------------------------------*/
inline int SCDateTime::GetTimePart(const int64_t DateTime)
{
	int64_t DateTimeAdjusted = ApplyToRoundOnSecond(DateTime);
	DateTimeAdjusted %= MICROSECONDS_PER_DAY; // remove the date part
	int64_t TimeInSeconds = DateTimeAdjusted / MICROSECONDS_PER_SECOND;

	if (TimeInSeconds >= SECONDS_PER_DAY)
		TimeInSeconds = 0;

	return static_cast<int>(TimeInSeconds);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int SCDateTime::GetDatePartRoundedSecondFromDouble(double DateTimeDouble)
{
	const int64_t DateTime = SCDateTimeDoubleToSCDateTime(DateTimeDouble);

	return GetDatePartRoundedSecond(DateTime);
}

/*============================================================================
	Static

	Gets the date part of a SCDateTime.  Returns the number of days since
	1899-12-30.
----------------------------------------------------------------------------*/
inline int SCDateTime::GetDatePartRoundedSecond(const int64_t DateTime)
{
	return static_cast<int>(ApplyToRoundOnSecond(DateTime) / MICROSECONDS_PER_DAY);
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int64_t SCDateTime::RoundToNearestMillisecond(const int64_t DateTime)
{
	const int64_t Value = ApplyToRoundOnMillisecond(DateTime);
	return Value - Value % MICROSECONDS_PER_MILLISECOND;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int64_t SCDateTime::GetMinimumDatePartInMicroseconds()
{
	const int64_t MinimumValue = INT64_MIN;
	return MinimumValue - MinimumValue % MICROSECONDS_PER_DAY;
}

/*============================================================================
	Static
----------------------------------------------------------------------------*/
inline int64_t SCDateTime::GetMaximumDatePartInMicroseconds()
{
	const int64_t MaximumValue = INT64_MAX;
	return MaximumValue - MaximumValue % MICROSECONDS_PER_DAY;
}

/*==========================================================================*/
inline SCDateTime::SCDateTime()
	: m_dt(DATETIME_UNSET)
{
}

#ifdef SCDATETIME_SUPPORT_CHRONO
/*============================================================================
	This constructor supports converting from any std::chrono::duration.
----------------------------------------------------------------------------*/
template<typename t_Rep, typename t_Period>
inline SCDateTime::SCDateTime
( const std::chrono::duration<t_Rep, t_Period> Duration
)
	: m_dt(std::chrono::duration_cast<std::chrono::microseconds>(Duration).count())
{
}

/*==========================================================================*/
inline SCDateTime::SCDateTime
( const std::chrono::system_clock::time_point TimePoint
)
	: SCDateTime(TimePoint - SCDATETIME_EPOCH_SYSTEM_CLOCK)
{
}
#endif

/*==========================================================================*/
inline SCDateTime::SCDateTime(double DateTime)
	: m_dt(SCDateTimeDoubleToSCDateTime(DateTime))
{
}

/*==========================================================================*/
inline SCDateTime::SCDateTime(const SCDateTime& DateTime)
	: m_dt(DateTime.m_dt)
{
}

/*==========================================================================*/
inline SCDateTime::SCDateTime(int Date, int TimeInSeconds)
	: m_dt(GetCombinedDateTimeInMicroseconds(Date, TimeInSeconds))
{
}

/*==========================================================================*/
inline SCDateTime::SCDateTime(int Year, int Month, int Day, int Hour, int Minute, int Second)
	: m_dt(GetYMDHMSToDateTime(Year, Month, Day, Hour, Minute, Second))
{
}

/*==========================================================================*/
inline SCDateTime::SCDateTime(int Year, int Month, int Day, int Hour, int Minute, int Second, int Millisecond)
	: m_dt(YMDHMSmSToDateTime(Year, Month, Day, Hour, Minute, Second, Millisecond))
{
}

/*==========================================================================*/
inline SCDateTime::SCDateTime(int Hour, int Minute, int Second, int Millisecond)
	: m_dt(DATETIME_UNSET)
{
	SetTimeHMS_MS(Hour, Minute, Second, Millisecond);
}

/*==========================================================================*/
inline void SCDateTime::ValidateAsCorrectDateTime()
{
	if (IsUnset())
		return;

	const char UpperByte
		= static_cast<char>((m_dt >> (sizeof(m_dt) - 1) * 8) & 0xFF);
	
	// Upper byte between 0x3E and 0x41 means positive double values of DateTime between 1899 and 9999 years
	// Upper byte between 0xBD and 0xC1 means negative double values of DateTime between -9999 and 1899 years
	if ((0x3E <= UpperByte && UpperByte <= 0x41) || (-67 <= UpperByte && UpperByte <= -63))
	{
		// The current value needs to be interpreted as a double value, and
		// then converted into the appropriate integer value.

		// Note: This method of copying the bytes from the current integer
		// value into the bytes of a double value, rather than using
		// reinterpret_cast, is necessary to avoid valid strict-aliasing
		// warnings.
		double DoubleValue = 0.0;
		static_assert(sizeof(DoubleValue) == sizeof(m_dt));
		memcpy(&DoubleValue, &m_dt, sizeof(m_dt));

		// Convert the double value into the correct internal value.
		m_dt = SCDateTimeDoubleToSCDateTime(DoubleValue);

		// Due to the fact that microseconds cannot be precisely represented
		// with SCDateTime as a double, we need to remove them.  Otherwise,
		// we will have erroneous microsecond values showing up.
		RoundToNearestMillisecond();
	}
}

/*==========================================================================*/
inline const SCDateTime& SCDateTime::operator = (const SCDateTime& DateTime)
{
	m_dt = DateTime.m_dt;
	return *this;
}

/*==========================================================================*/
inline const SCDateTime& SCDateTime::operator += (const SCDateTime& DateTime)
{
	m_dt += DateTime.m_dt;
	return *this;
}

/*==========================================================================*/
inline const SCDateTime& SCDateTime::operator -= (const SCDateTime& DateTime)
{
	m_dt -= DateTime.m_dt;
	return *this;
}

/*==========================================================================*/
inline bool SCDateTime::operator == (const SCDateTime& DateTime) const
{
	return GetInternalDateTime() == DateTime.GetInternalDateTime();
}

/*==========================================================================*/
inline bool SCDateTime::operator != (const SCDateTime& DateTime) const
{
	return !this->operator ==(DateTime);
}

/*==========================================================================*/
inline bool SCDateTime::operator < (const SCDateTime& DateTime) const
{
	return GetInternalDateTime() < DateTime.GetInternalDateTime();
}

/*==========================================================================*/
inline bool SCDateTime::operator <= (const SCDateTime& DateTime) const
{
	return !this->operator >(DateTime);
}

/*==========================================================================*/
inline bool SCDateTime::operator > (const SCDateTime& DateTime) const
{
	return GetInternalDateTime() > DateTime.GetInternalDateTime();
}

/*==========================================================================*/
inline bool SCDateTime::operator >= (const SCDateTime& DateTime) const
{
	return !this->operator <(DateTime);
}

#ifdef SCDATETIME_SUPPORT_CHRONO
/*==========================================================================*/
inline SCDateTime::operator std::chrono::system_clock::time_point() const
{
	return (SCDATETIME_EPOCH_SYSTEM_CLOCK + std::chrono::microseconds(m_dt));
}
#endif

/*==========================================================================*/
inline void SCDateTime::Clear()
{
	m_dt = DATETIME_UNSET;
}

/*==========================================================================*/
inline void SCDateTime::SetToMaximum()
{
	*this = GetMaximumDate();
}

/*==========================================================================*/
inline bool SCDateTime::IsMaximum() const
{
	return operator == (GetMaximumDate());
}
/*==========================================================================*/
inline bool SCDateTime::IsUnset() const
{
	return m_dt == DATETIME_UNSET;
}

/*============================================================================
	Returns true only if the date is not at or before the base date of
	1900-01-01.
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsDateSet() const
{
	return (GetDate() > 0);
}
/*==========================================================================*/
inline bool SCDateTime::IsTimeAtMidnight() const
{
	return GetTimeInSeconds() == 0;
}

/*==========================================================================*/
inline void SCDateTime::ClearDate()
{
	m_dt %= MICROSECONDS_PER_DAY;	// drop date part to keep time part
}

/*==========================================================================*/
inline void SCDateTime::SetAsNegative()
{
	if (m_dt <= 0)
		return;

	m_dt = -m_dt;
}

/*==========================================================================*/
inline int SCDateTime::GetDate() const
{
	return GetDatePart(GetInternalDateTime());
}

/*==========================================================================*/
inline int SCDateTime::GetDateMS() const
{
	return GetDatePart(GetInternalDateTime());
}

/*============================================================================
	Returns the date and ignores the time.  There is no rounding.  If the
	time is at the last microsecond of the date, then the same date is
	returned.
----------------------------------------------------------------------------*/
inline int SCDateTime::GetDateUS() const
{
	return static_cast<int>(GetInternalDateTime() / MICROSECONDS_PER_DAY);
}

/*==========================================================================*/
inline SCDateTime SCDateTime::GetDateAsSCDateTime() const
{
	return SCDateTime(GetDate(), 0);
}
/*==========================================================================*/
inline int SCDateTime::GetDays() const
{
	return GetDate();
}

/*==========================================================================*/
inline int SCDateTime::GetTime() const
{
	return GetTimePartInSeconds(GetInternalDateTime());
}

/*==========================================================================*/
inline int SCDateTime::GetTimeInSeconds() const
{
	return GetTime();
}

/*==========================================================================*/
inline int SCDateTime::GetTimeInMilliseconds() const
{
	int64_t TimeInMilliseconds = 0;
	int64_t DateTime = ApplyToRoundOnMillisecond(m_dt);

	DateTime %= MICROSECONDS_PER_DAY; // remove the date part

	TimeInMilliseconds = DateTime / MICROSECONDS_PER_MILLISECOND;

	if (TimeInMilliseconds >= MILLISECONDS_PER_DAY)
		TimeInMilliseconds = 0;

	return static_cast<int>(TimeInMilliseconds);
}

/*==========================================================================*/
inline int SCDateTime::GetTimeInSecondsWithoutMilliseconds() const
{
	return GetTimePartInSeconds(GetInternalDateTime());
}

/*==========================================================================*/
inline SCDateTime SCDateTime::GetTimeAsSCDateTime() const
{
	SCDateTime DateTime = GetAbsoluteValue();
	DateTime.m_dt %= MICROSECONDS_PER_DAY;	// remove date part
	return DateTime;
}

/*==========================================================================*/
inline SCDateTime SCDateTime::GetTimeAsSCDateTimeMS() const
{
	return GetTimeAsSCDateTime();
}

/*==========================================================================*/
inline double SCDateTime::GetTimeAsDouble() const
{
	return static_cast<double>(GetTimeAsSCDateTime().GetInternalDateTime())
		/ MICROSECONDS_PER_DAY;
}

/*==========================================================================*/
inline SCDateTime SCDateTime::GetDateTimeRoundedToSeconds() const
{
	SCDateTime RoundedDateTime(*this);

	RoundedDateTime.m_dt = ApplyToRoundOnSecond(RoundedDateTime.m_dt);
	RoundedDateTime.m_dt -= RoundedDateTime.m_dt % MICROSECONDS_PER_SECOND;

	return RoundedDateTime;
}

/*==========================================================================*/
inline void SCDateTime::GetDateYMD(int& Year, int& Month, int& Day) const
{
	//DATE_TO_YMD(GetDate(), Year, Month, Day);

	int Hour = 0;
	int Minute = 0;
	int Second = 0;
	int Microsecond = 0;
	DateTimeToYMDHMSmS(m_dt, Year, Month, Day, Hour, Minute, Second, Microsecond, true);
}

/*==========================================================================*/
inline void SCDateTime::GetTimeHMS(int& Hour, int& Minute, int& Second) const
{
	int64_t TimeOnly = m_dt;
	TimeOnly %= MICROSECONDS_PER_DAY; // remove the date part
	const int TimeInSeconds = static_cast<int>(TimeOnly / MICROSECONDS_PER_SECOND);

	Second = GetSecondOfTime(TimeInSeconds);
	Minute = GetMinuteOfTime(TimeInSeconds);
	Hour = GetHourOfTime(TimeInSeconds);
}

/*==========================================================================*/
inline void SCDateTime::GetDateTimeYMDHMS(int& Year, int& Month, int& Day, int& Hour, int& Minute, int& Second) const
{
	int Millisecond = 0;
	DateTimeToYMDHMSmS(m_dt, Year, Month, Day, Hour, Minute, Second, Millisecond);
}

/*==========================================================================*/
inline void SCDateTime::GetDateTimeYMDHMS_MS(int& Year, int& Month, int& Day, int& Hour, int& Minute, int& Second, int& Millisecond) const
{
	DateTimeToYMDHMSmS(m_dt, Year, Month, Day, Hour, Minute, Second, Millisecond);
}

/*==========================================================================*/
inline void SCDateTime::GetDateTimeYMDHMS_US(int& Year, int& Month, int& Day, int& Hour, int& Minute, int& Second, int& Microsecond) const
{
	DateTimeToYMDHMSmS(m_dt, Year, Month, Day, Hour, Minute, Second, Microsecond, true);
}

/*==========================================================================*/
inline int SCDateTime::GetYear() const
{
	int Year = 0, Month = 0, Day = 0;
	GetDateYMD(Year, Month, Day);
	return Year;
}

/*============================================================================
	Note: The return value matches the values of MonthEnum.
----------------------------------------------------------------------------*/
inline int SCDateTime::GetMonth() const
{
	int Year = 0, Month = 0, Day = 0;
	GetDateYMD(Year, Month, Day);
	return Month;
}

/*==========================================================================*/
inline int SCDateTime::GetDay() const
{
	int Year, Month, Day;
	GetDateYMD(Year, Month, Day);
	return Day;
}

/*==========================================================================*/
inline int SCDateTime::GetHour() const
{
	return GetHourOfTime(GetTime());
}

/*==========================================================================*/
inline int SCDateTime::GetMinute() const
{
	return GetMinuteOfTime(GetTime());
}

/*==========================================================================*/
inline int SCDateTime::GetSecond() const
{
	return GetSecondOfTime(GetTime());
}

/*==========================================================================*/
inline int SCDateTime::GetMicrosecond() const
{
	return static_cast<int>(GetInternalDateTime() % MICROSECONDS_PER_MILLISECOND);
}

/*==========================================================================*/
inline int SCDateTime::GetMillisecond() const
{
	return GetMillisecondsPart(GetInternalDateTime());
}

/*==========================================================================*/
// Returns DayOfWeekEnum
inline int SCDateTime::GetDayOfWeek() const
{
	return GetDayOfWeek(GetDate());
}

/*==========================================================================*/
// Returns DayOfWeekEnum
inline const char* SCDateTime::GetDayOfWeekString() const
{
	const int DayOfWeek = GetDayOfWeek();

	if (DayOfWeek < 0 || DayOfWeek >= DAYS_PER_WEEK)
		return "";

	return FULL_NAME_FOR_DAY_OF_WEEK[DayOfWeek];
}

/*==========================================================================*/
inline int SCDateTime::GetDayOfWeekMondayBased() const
{
	return GetDayOfWeekMondayBased(GetDate());
}

/*==========================================================================*/
inline int SCDateTime::GetQuarterNumber() const
{
	switch (GetMonth())
	{
		case JANUARY:
		case FEBRUARY:
		case MARCH:
		return 1;

		case APRIL:
		case MAY:
		case JUNE:
		return 2;

		case JULY:
		case AUGUST:
		case SEPTEMBER:
		return 3;

		case OCTOBER:
		case NOVEMBER:
		case DECEMBER:
		return 4;
	}

	return 0;// Unknown
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetToPriorSundayForDateTime(const SCDateTime& OriginalDateTime)
{
	m_dt = OriginalDateTime.GetInternalDateTime();
	SetTime(0);
	SubtractDays(OriginalDateTime.GetDayOfWeek());
	return *this;
}

/*==========================================================================*/
inline std::int64_t SCDateTime::AsMicrosecondsSinceBaseDate() const
{
	return m_dt;
}

/*==========================================================================*/
inline std::int64_t SCDateTime::AsMillisecondsSinceBaseDate() const
{
	return m_dt / MICROSECONDS_PER_MILLISECOND;
}

/*==========================================================================*/
inline std::int64_t SCDateTime::AsSecondsSinceBaseDate() const
{
	return m_dt / MICROSECONDS_PER_SECOND;
}

/*==========================================================================*/
inline std::int64_t SCDateTime::GetMillisecondsSinceBaseDate() const
{
	return static_cast<int64_t>(ApplyToRoundDouble(GetFloatMillisecondsSinceBaseDate()));
}

/*==========================================================================*/
inline std::int64_t SCDateTime::GetSecondsSinceBaseDate() const
{
	return static_cast<int64_t>(ApplyToRoundDouble(GetFloatSecondsSinceBaseDate()));
}

/*==========================================================================*/
inline int SCDateTime::GetMinutesSinceBaseDate() const
{
	return static_cast<int>(ApplyToRoundDouble(GetFloatMinutesSinceBaseDate()));
}

/*==========================================================================*/
inline int SCDateTime::GetHoursSinceBaseDate() const
{
	return static_cast<int>(ApplyToRoundDouble(GetFloatHoursSinceBaseDate()));
}

/*==========================================================================*/
inline int SCDateTime::GetDaysSinceBaseDate() const
{
	return static_cast<int>(ApplyToRoundDouble(GetFloatDaysSinceBaseDate()));
}

/*==========================================================================*/
inline int SCDateTime::GetWeeksSinceBaseDate() const
{
	return static_cast<int>(ApplyToRoundDouble(GetFloatWeeksSinceBaseDate()));
}

/*==========================================================================*/
inline int SCDateTime::GetYearsSinceBaseDate() const
{
	return static_cast<int>(ApplyToRoundDouble(GetFloatYearsSinceBaseDate()));
}

/*==========================================================================*/
inline double SCDateTime::GetFloatMillisecondsSinceBaseDate() const
{
	return static_cast<double>(GetInternalDateTime()) / MICROSECONDS_PER_MILLISECOND;
}

/*==========================================================================*/
inline double SCDateTime::GetFloatSecondsSinceBaseDate() const
{
	return static_cast<double>(GetInternalDateTime()) / MICROSECONDS_PER_SECOND;
}

/*==========================================================================*/
inline double SCDateTime::GetFloatMinutesSinceBaseDate() const
{
	return static_cast<double>(GetInternalDateTime()) / MICROSECONDS_PER_MINUTE;
}

/*==========================================================================*/
inline double SCDateTime::GetFloatHoursSinceBaseDate() const
{
	return static_cast<double>(GetInternalDateTime()) / MICROSECONDS_PER_HOUR;
}

/*==========================================================================*/
inline double SCDateTime::GetFloatDaysSinceBaseDate() const
{
	return static_cast<double>(GetInternalDateTime()) / MICROSECONDS_PER_DAY;
}

/*==========================================================================*/
inline double SCDateTime::GetFloatWeeksSinceBaseDate() const
{
	return static_cast<double>(GetInternalDateTime()) / MICROSECONDS_PER_DAY / DAYS_PER_WEEK;
}

/*==========================================================================*/
inline double SCDateTime::GetFloatYearsSinceBaseDate() const
{
	return static_cast<double>(GetInternalDateTime()) / MICROSECONDS_PER_DAY / DAYS_IN_YEAR;
}

/*==========================================================================*/
inline int SCDateTime::GetDateDifferenceInDays(const SCDateTime& DateTime) const
{
	return GetDate() - DateTime.GetDate();
}

/*==========================================================================*/
inline bool SCDateTime::IsNegative() const
{
	return m_dt < 0;
}

/*==========================================================================*/
inline SCDateTime SCDateTime::GetAbsoluteValue() const
{
	SCDateTime DateTime = *this;
	DateTime.m_dt = abs(DateTime.m_dt);
	return DateTime;
}

/*==========================================================================*/
inline double SCDateTime::GetAsDouble() const
{
	return SCTimeInMicrosecondsToSCDateTimeAsDouble(m_dt);
}

/*==========================================================================*/
// When UseSaturdayData is true, then Saturday data is not considered part of the weekend.
inline bool SCDateTime::IsWeekend(const bool UseSaturdayData) const
{
	const int DayOfWeek = GetDayOfWeek();

	return ((!UseSaturdayData && DayOfWeek == SATURDAY) || DayOfWeek == SUNDAY);
}

/*==========================================================================*/
inline bool SCDateTime::IsSaturday() const
{
	return (GetDayOfWeek() == SATURDAY);
}

/*==========================================================================*/
inline bool SCDateTime::IsSunday() const
{
	return (GetDayOfWeek() == SUNDAY);
}

/*==========================================================================*/
inline bool SCDateTime::IsMonday() const
{
	return (GetDayOfWeek() == MONDAY);
}

/*==========================================================================*/
inline bool SCDateTime::IsGivenTimeWithinGivenTimeRange(const SCDateTime& DateTimeToCompareTo, const SCDateTime& TimeWithin)
{
	return abs(GetInternalDateTime() - DateTimeToCompareTo.GetInternalDateTime()) <= TimeWithin.GetInternalDateTime();
}

/*==========================================================================*/
inline int SCDateTime::GetBusinessDaysBetweenDates(const SCDateTime& FutureDate) const
{
	if (*this >= FutureDate)
		return 0;

	int NumberOfBusinessDays = 0;
	const int StartDate = GetDate();
	const int EndDate = FutureDate.GetDate();

	for (int DateValue = StartDate; DateValue < EndDate; DateValue++)
	{
		const SCDateTime BusinessDayCheck(DateValue, 0);
		if (BusinessDayCheck.IsWeekend())
			continue;

		NumberOfBusinessDays++;
	}

	return NumberOfBusinessDays;
}

/*==========================================================================*/
inline bool SCDateTime::IsSameDate(const SCDateTime& DateTime) const
{
	return GetDate() == DateTime.GetDate();
}

/*============================================================================
	Returns true only if the given DateTime is at exactly the same date and
	hour as this SCDateTime.  Any minutes, seconds, or smaller components are
	excluded from the comparison.
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsSameTimeToHour(const SCDateTime& DateTime) const
{
	const int64_t ThisHour = GetInternalDateTime() / MICROSECONDS_PER_HOUR;
	const int64_t ThatHour = DateTime.GetInternalDateTime() / MICROSECONDS_PER_HOUR;

	return (ThatHour == ThisHour);
}

/*============================================================================
	Returns true only if the given DateTime is at exactly the same date, hour,
	and minute as this SCDateTime.  Any seconds, milliseconds, or smaller
	components are excluded from the comparison.
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsSameTimeToMinute(const SCDateTime& DateTime) const
{
	const int64_t ThisMinute = GetInternalDateTime() / MICROSECONDS_PER_MINUTE;
	const int64_t ThatMinute = DateTime.GetInternalDateTime() / MICROSECONDS_PER_MINUTE;

	return (ThatMinute == ThisMinute);
}

/*============================================================================
	Returns true only if the given DateTime is at exactly the same date, hour,
	minute, and second as this SCDateTime.  Any milliseconds, or smaller
	components are excluded from the comparison.
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsSameTimeToSecond(const SCDateTime& DateTime) const
{
	const int64_t ThisSecond = GetInternalDateTime() / MICROSECONDS_PER_SECOND;
	const int64_t ThatSecond = DateTime.GetInternalDateTime() / MICROSECONDS_PER_SECOND;

	return (ThatSecond == ThisSecond);
}

/*============================================================================
	Returns true only if the given DateTime is at exactly the same date, hour,
	minute, second, and millisecond as this SCDateTime.  Any smaller
	components are excluded from the comparison.
----------------------------------------------------------------------------*/
inline bool SCDateTime::IsSameTimeToMillisecond(const SCDateTime& DateTime) const
{
	const int64_t ThisMillisecond = GetInternalDateTime() / MICROSECONDS_PER_MILLISECOND;
	const int64_t ThatMillisecond = DateTime.GetInternalDateTime() / MICROSECONDS_PER_MILLISECOND;

	return (ThatMillisecond == ThisMillisecond);
}

/*==========================================================================*/
inline void SCDateTime::RoundDateTimeDownToMinute()
{
	m_dt -= m_dt % MICROSECONDS_PER_MINUTE;
}

/*==========================================================================*/
inline void SCDateTime::RoundDateTimeDownToSecond()
{
	m_dt -= m_dt % MICROSECONDS_PER_SECOND;
}

/*==========================================================================*/
inline void SCDateTime::RoundDateTimeDownToMillisecond()
{
	m_dt -= m_dt % MICROSECONDS_PER_MILLISECOND;
}

/*==========================================================================*/
inline void SCDateTime::RoundToNearestSecond()
{
	m_dt = ApplyToRoundOnSecond(GetInternalDateTime());
	m_dt -= m_dt % MICROSECONDS_PER_SECOND;
}

/*==========================================================================*/
inline void SCDateTime::RoundToNearestMillisecond()
{
	m_dt = RoundToNearestMillisecond(GetInternalDateTime());
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetDateTimeAsDouble(double DateTime)
{
	m_dt = SCDateTimeDoubleToSCDateTime(DateTime);
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetDateTime(int Date, int Time)
{
	m_dt = Date * MICROSECONDS_PER_DAY + Time * MICROSECONDS_PER_SECOND;
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetDate(int Date)
{
	m_dt %= MICROSECONDS_PER_DAY;	// drop date part to keep time part
	m_dt += Date * MICROSECONDS_PER_DAY;	// add date part
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetDate(const SCDateTime& Date)
{
	m_dt %= MICROSECONDS_PER_DAY;	// drop date part to keep time part
	m_dt += Date.m_dt - Date.m_dt % MICROSECONDS_PER_DAY;	// add date part

	return *this;
}

/*==========================================================================*/
// Time is in seconds.
inline SCDateTime& SCDateTime::SetTime(int Time)
{
	m_dt += Time * MICROSECONDS_PER_SECOND - m_dt % MICROSECONDS_PER_DAY;
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetTimeToMaximum()
{
	SetTime(0);
	
	m_dt += MICROSECONDS_PER_DAY - 1;

	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetTimeFromSCDateTime(const SCDateTime& Time)
{
	m_dt += Time.m_dt % MICROSECONDS_PER_DAY - m_dt % MICROSECONDS_PER_DAY;
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetDateYMD(int Year, int Month, int Day)
{
	return SetDate(SCDateTime::YMDToDate(Year, Month, Day));
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetTimeHMS(int Hour, int Minute, int Second)
{
	return SetTime(HMSToTime(Hour, Minute, Second));
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetTimeHMS_MS(int Hour, int Minute, int Second, int Millisecond)
{
	SetTimeHMS(Hour, Minute, Second);
	m_dt += (Millisecond * MICROSECONDS_PER_MILLISECOND);
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetTimeHMS_US(int Hour, int Minute, int Second, int Microsecond)
{
	SetTimeHMS(Hour, Minute, Second);
	AddMicroseconds(Microsecond);

	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetDateTimeYMDHMS(int Year, int Month, int Day, int Hour, int Minute, int Second)
{
	m_dt = GetYMDHMSToDateTime(Year, Month, Day, Hour, Minute, Second);
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetDateTimeYMDHMS_MS(int Year, int Month, int Day, int Hour, int Minute, int Second, int Millisecond)
{
	m_dt = YMDHMSmSToDateTime(Year, Month, Day, Hour, Minute, Second, Millisecond);
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetDateTimeYMDHMS_US(int Year, int Month, int Day, int Hour, int Minute, int Second, int Microsecond)
{
	m_dt = GetYMDHMSToDateTime(Year, Month, Day, Hour, Minute, Second);
	AddMicroseconds(Microsecond);

	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetFromUNIXTimeInSeconds(time_t UNIXTime)
{
	m_dt = UNIXTimeToSCDateTimeUNIX(UNIXTime);
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetUNIXTimeWithMilliseconds(double UNIXTimeWithMilliseconds)
{
	m_dt = UNIXTimeWithMillisecondsToSCDateTimeUNIX(UNIXTimeWithMilliseconds);
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::AddMicroseconds(int64_t Microseconds)
{
	m_dt += Microseconds;

	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SubtractMicroseconds(int Microseconds)
{
	m_dt -= Microseconds;

	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::AddMilliseconds(int Milliseconds)
{
	m_dt += Milliseconds * MICROSECONDS_PER_MILLISECOND;
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SubtractMilliseconds(int Milliseconds)
{
	m_dt -= Milliseconds * MICROSECONDS_PER_MILLISECOND;
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::AddSeconds(int Seconds)
{
	m_dt += Seconds * MICROSECONDS_PER_SECOND;
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SubtractSeconds(int Seconds)
{
	m_dt -= Seconds * MICROSECONDS_PER_SECOND;
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::AddMinutes(int Minutes)
{
	m_dt += Minutes * MICROSECONDS_PER_MINUTE;

	return *this;
}
/*==========================================================================*/
inline SCDateTime& SCDateTime::SubtractMinutes(int Minutes)
{
	m_dt -= Minutes * MICROSECONDS_PER_MINUTE;
	return *this;
}
/*==========================================================================*/
inline SCDateTime& SCDateTime::AddHours(int Hours)
{
	m_dt += Hours * MICROSECONDS_PER_HOUR;
	return *this;
}
/*==========================================================================*/
inline SCDateTime& SCDateTime::SubtractHours(int Hours)
{
	m_dt -= Hours * MICROSECONDS_PER_HOUR;
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::AddDays(int Days)
{
	m_dt += Days * MICROSECONDS_PER_DAY;
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SubtractDays(int Days)
{
	m_dt -= Days * MICROSECONDS_PER_DAY;
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::AddYears(int Years)
{
	int CurrentYear = 0;
	int CurrentMonth = 0;
	int CurrentDay = 0;
	int CurrentHour = 0;
	int CurrentMinute = 0;
	int CurrentSecond = 0;
	int CurrentMicrosecond = 0;

	GetDateTimeYMDHMS_US(CurrentYear, CurrentMonth, CurrentDay, CurrentHour, CurrentMinute, CurrentSecond, CurrentMicrosecond);

	CurrentYear += Years;

	SetDateTimeYMDHMS_US(CurrentYear, CurrentMonth, CurrentDay, CurrentHour, CurrentMinute, CurrentSecond, CurrentMicrosecond);

	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SubtractYears(int Years)
{
	return AddYears(-Years);
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetDayToLastDayInMonth()
{
	int Year = 0, Month = 0, Day = 0;
	GetDateYMD(Year, Month, Day);

	Day = SCDateTime::GetDaysInMonth(Month, Year);

	SetDateYMD(Year, Month, Day);
	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::SetDateToFirstDayInPriorMonth()
{
	int Year = 0, Month = 0, Day = 0;
	GetDateYMD(Year, Month, Day);

	Month--;
	if (Month <= 0)
	{
		Year--;
		Month = 12;
	}

	SetDateYMD(Year, Month, 1);

	return *this;
}

/*==========================================================================*/
inline SCDateTime& SCDateTime::MultiplyTime(double Multiplier)
{
	m_dt = static_cast<int64_t>(ApplyToRoundDouble(static_cast<double>(m_dt) * Multiplier));
	return *this;
}

/*==========================================================================*/
inline time_t SCDateTime::ToUNIXTime() const
{
	if (IsUnset())
		return 0;

	return static_cast<time_t>(ApplyToRoundDouble(ToFloatUNIXTime()));
}

/*==========================================================================*/
inline double SCDateTime::ToFloatUNIXTime() const
{
	if (IsUnset())
		return 0.0;

	return static_cast<double>
		( m_dt - SCDATETIME_UNIX_EPOCH_DATE * MICROSECONDS_PER_DAY
		) / MICROSECONDS_PER_SECOND;
}

/*==========================================================================*/
inline int64_t SCDateTime::ToUNIXTimeInMilliseconds() const
{
	if (IsUnset())
		return 0;

	return static_cast<int64_t>
		( ApplyToRoundDouble
			( static_cast<double>
				( m_dt - SCDATETIME_UNIX_EPOCH_DATE * MICROSECONDS_PER_DAY
				) / MICROSECONDS_PER_MILLISECOND
			)
		);
}

/*==========================================================================*/
inline int64_t SCDateTime::ToUNIXTimeInMicroseconds() const
{
	if (IsUnset())
		return DATETIME_UNSET;

	return m_dt - (SCDATETIME_UNIX_EPOCH_DATE * MICROSECONDS_PER_DAY);
}

/*==========================================================================*/
inline double SCDateTime::ToUNIXTimeWithMillisecondsFraction() const
{
	if (IsUnset())
		return DATETIME_UNSET_DOUBLE;

	return static_cast<double>(ToUNIXTimeInMilliseconds())
		/ MILLISECONDS_PER_SECOND;
}

/*==========================================================================*/
inline double SCDateTime::ToUNIXTimeWithMicrosecondsFraction() const
{
	if (IsUnset())
		return DATETIME_UNSET_DOUBLE;

	return static_cast<double>(ToUNIXTimeInMicroseconds())
		/ MICROSECONDS_PER_SECOND;
}

/*==========================================================================*/
inline void SCDateTime::SetFromUNIXTimeMilliseconds(int64_t UNIXTimeMilliseconds)
{
	if (IsUnset(UNIXTimeMilliseconds))
		m_dt = DATETIME_UNSET;
	else
	{
		m_dt = UNIXTimeMilliseconds * MICROSECONDS_PER_MILLISECOND + SCDATETIME_UNIX_EPOCH_DATE * MICROSECONDS_PER_DAY;
	}
}

/*==========================================================================*/
inline void SCDateTime::SetFromUNIXTimeMicroseconds(int64_t UNIXTimeMicroseconds)
{
	if (IsUnset(UNIXTimeMicroseconds))
		m_dt = DATETIME_UNSET;
	else
		m_dt = UNIXTimeMicroseconds + SCDATETIME_UNIX_EPOCH_DATE * MICROSECONDS_PER_DAY;
}

/*==========================================================================*/
inline void SCDateTime::SetFromUnixTimeInDays(const int Days)
{
	if (Days != 0)
		m_dt = Days * MICROSECONDS_PER_DAY + SCDATETIME_UNIX_EPOCH_DATE * MICROSECONDS_PER_DAY;
	else
		m_dt = 0;
}
/*==========================================================================*/
inline void SCDateTime::SetFromUNIXTimeMillisecondsFraction(const double UNIXTimeMillisecondsFraction)
{
	if (UNIXTimeMillisecondsFraction == 0)
	{
		m_dt = DATETIME_UNSET;
		return;
	}

	// 1 ms equals .001.

	m_dt = static_cast<int64_t>(ApplyToRoundDouble(UNIXTimeMillisecondsFraction * MILLISECONDS_PER_SECOND)) * MICROSECONDS_PER_MILLISECOND + SCDATETIME_UNIX_EPOCH_DATE * MICROSECONDS_PER_DAY;
}

/*==========================================================================*/
inline void SCDateTime::SetFromUNIXTimeMicrosecondsFraction(const double UNIXTimeMicrosecondsFraction)
{
	if (UNIXTimeMicrosecondsFraction == 0)
	{
		m_dt = DATETIME_UNSET;
		return;
	}

	//Example: 1 us = .000001.

	m_dt = static_cast<int64_t>(ApplyToRoundDouble(UNIXTimeMicrosecondsFraction * MICROSECONDS_PER_SECOND)) + SCDATETIME_UNIX_EPOCH_DATE * MICROSECONDS_PER_DAY;
}

/*==========================================================================*/
//Static
inline SCDateTime SCDateTime::GetMinimumDate()
{
	return MICROSECONDS(GetMinimumDatePartInMicroseconds());
}

/*==========================================================================*/
//Static
inline SCDateTime SCDateTime::GetMaximumDate()
{
	return MICROSECONDS(GetMaximumDatePartInMicroseconds());
}

/*==========================================================================*/
//Static
inline SCDateTime SCDateTime::FromDouble(const double DateTimeAsDouble)
{
	return DAYS_Fraction(DateTimeAsDouble);
}

/*==========================================================================*/
inline std::int64_t SCDateTimeToUNIXTimeRemoveMilliseconds(SCDateTime DateTime)
{
	DateTime.RoundDateTimeDownToSecond();
	return DateTime.ToUNIXTimeInMicroseconds() / MICROSECONDS_PER_SECOND;
}

/*==========================================================================*/
inline SCDateTime operator + (const SCDateTime& DateTimeA, const SCDateTime& DateTimeB)
{
	SCDateTime Result = DateTimeA;
	Result += DateTimeB;

	return Result;
}

/*==========================================================================*/
inline SCDateTime operator - (const SCDateTime& DateTimeA, const SCDateTime& DateTimeB)
{
	SCDateTime Result = DateTimeA;
	Result -= DateTimeB;

	return Result;
}

/*==========================================================================*/
inline SCDateTime GetNextMillisecondForSameSecondDateTime(const SCDateTime& PreviousDateTime, SCDateTime NextDateTime)
{
	//Purpose: We need to make a new record timestamp unique by using milliseconds.
	const SCDateTime PreviousDateTimeCopy(PreviousDateTime);

	if (PreviousDateTimeCopy.IsSameTimeToSecond(NextDateTime)) //Timestamp to the second is the same.  
	{
		const int Milliseconds = PreviousDateTimeCopy.GetMillisecond();

		if (Milliseconds >= MILLISECONDS_PER_SECOND - 1)
			NextDateTime = PreviousDateTimeCopy;
		else
			NextDateTime = PreviousDateTimeCopy + SCDateTime::MILLISECONDS(1);
	}

	return NextDateTime;
}

/*==========================================================================*/
inline SCDateTime GetNextMicrosecondForSameMillisecondDateTime_AllowSkippedMicroseconds(const SCDateTime PreviousDateTime, SCDateTime NextDateTime)
{
	//Purpose: We need to make a new record timestamp unique by using microseconds.

	if (PreviousDateTime.IsSameTimeToMillisecond(NextDateTime) //Timestamp to the millisecond is the same.  
		&& NextDateTime <= PreviousDateTime)// Skip this if NextDateTime is greater than PreviousDateTime
	{
		const int Microseconds = PreviousDateTime.GetMicrosecond();

		if (Microseconds >= MICROSECONDS_PER_MILLISECOND - 1)
			NextDateTime = PreviousDateTime;
		else
			NextDateTime = PreviousDateTime + SCDateTime::MICROSECONDS(1);
	}

	return NextDateTime;
}

/*==========================================================================*/
//	Purpose: We need to make a new record timestamp unique by using microseconds.
inline SCDateTime GetNextMicrosecondForSameMillisecondDateTime(const SCDateTime& PreviousDateTime, SCDateTime NextDateTime)
{
	if (PreviousDateTime.IsSameTimeToMillisecond(NextDateTime)) //Timestamp to the millisecond is the same.  
	{
		NextDateTime = PreviousDateTime;
		
		const int Microseconds = PreviousDateTime.GetMicrosecond();
		if (Microseconds < MICROSECONDS_PER_MILLISECOND - 1)
			NextDateTime.AddMicroseconds(1);
	}

	return NextDateTime;
}

/*==========================================================================*/
//	Purpose: We need to make a new record timestamp unique by using microseconds.
inline SCDateTime GetNextMicrosecondForSameSecondDateTime(const SCDateTime& PreviousDateTime, SCDateTime NextDateTime)
{
	if (PreviousDateTime.IsSameTimeToSecond(NextDateTime)) //Timestamp to the second is the same.  
	{
		NextDateTime = PreviousDateTime;

		const int Microseconds = PreviousDateTime.GetMicrosecond();
		if (Microseconds < MICROSECONDS_PER_MILLISECOND - 1)
			NextDateTime.AddMicroseconds(1);
	}

	return NextDateTime;
}


/*****************************************************************************
// SCDateTimeSpan

The SCDateTimeSpan object wraps a int64_t value
representing a time span between two SCDateTime objects.

----------------------------------------------------------------------------*/
class SCDateTimeSpan
{
public:
	SCDateTime m_TimeSpan;

	SCDateTimeSpan SetTimeSpan(const SCDateTime& FirstDateTime, const SCDateTime& SecondDateTime)
	{
		m_TimeSpan = FirstDateTime;
		m_TimeSpan -= SecondDateTime;

		return *this;
	}

	SCDateTime GetTimeSpan() const
	{
		return m_TimeSpan;
	}

	SCDateTimeSpan& operator = (double TimeSpan)
	{
		m_TimeSpan.SetDateTimeAsDouble(TimeSpan);

		return *this;
	}
};

