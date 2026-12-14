
// File Name: scstructures.h

// Notice: Changes to existing data structures and types in this file need to consider that existing custom studies can be affected by this.  There must not be changes to existing members.

//2026-10-06: Quantity, Volume, Size names checked and verified using double instead of float, or integer where needed.

#ifndef _SCSTRUCTURES_H_
#define _SCSTRUCTURES_H_

#ifndef NOMINMAX
// If NOMINMAX is not already defined, make a note if it so that it can be
// disabled at a later point.
#define SC_UNDEF_NOMINMAX
#endif

#include <windows.h> //Main Windows SDK header file
#include <stdio.h> //This header is for input/output including file input/output
#include <stdarg.h>
#include <float.h>
#include <io.h>
#define _USE_MATH_DEFINES
#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <algorithm>
#include <cstdlib>

#ifdef __GNUC__
// cstdlib on MinGW/GCC appears to always define NOMINMAX, which is not
// usually desired on remote builds for custom study DLLs.
//
// Note: we do not want do undefine NOMINMAX if it was intentionally defined
// earlier than this include.
#ifdef SC_UNDEF_NOMINMAX
#undef NOMINMAX
#endif
#endif

#include <csignal>
#include <csetjmp>
#include <cstdarg>
#include <typeinfo>
#include <bitset>
#include <functional>
#include <utility>
#include <ctime>
#include <cstddef>
#include <new>
#include <memory>
#include <climits>
#include <cfloat>
#include <limits>
#include <exception>
#include <stdexcept>
#include <cassert>
#include <cerrno>
#include <cctype>
#include <cwctype>
#include <cstring>
#include <cwchar>
#include <string>
#include <vector>
#include <deque>
#include <list>
#include <set>
#include <map>
#include <stack>
#include <queue>
#include <algorithm>
#include <iterator>
#include <cmath>
#include <complex>
#include <valarray>
#include <numeric>
#include <iosfwd>
#include <ios>
#include <istream>
#include <ostream>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <streambuf>
#include <cstdio>
#include <cstdint>
#include <cmath>
#include <chrono>

#ifndef NOMINMAX
#ifndef max
#define max(a,b)            (((a) > (b)) ? (a) : (b))
#endif

#ifndef min
#define min(a,b)            (((a) < (b)) ? (a) : (b))
#endif
#endif

#define RGB_COLOR(r,g,b)		((uint32_t)(((uint8_t)(r)|((uint16_t)((uint8_t)(g))<<8))|(((uint32_t)(uint8_t)(b))<<16)))

/*==========================================================================*/

#include "ACSILTypes.h"
#include "scconstants.h"
#include "scdatetime.h"
#include "SCSymbolData.h"
#include "sccolors.h"
#include "VAPContainer.h"
#include "SCString.h"

struct s_sc;// forward declaration

typedef s_sc& SCStudyInterfaceRef;


#define SCDLLEXPORT extern "C" __declspec(dllexport)
#define SCDLLCALL __cdecl

#define SCSFExport SCDLLEXPORT void SCDLLCALL  // Use SCSFExport when defining a study function

#define SCDLLName(DLLName) \
	SCDLLEXPORT int SCDLLCALL scdll_DLLVersion() { return SC_DLL_VERSION; } \
	SCDLLEXPORT const char* SCDLLCALL scdll_DLLName() { return DLLName; }

typedef void (SCDLLCALL* fp_ACSGDIFunction)(HWND WindowHandle, HDC DeviceContext, SCStudyInterfaceRef);

/*==========================================================================*/

// Changed in version 2894
struct s_TimeAndSales//Reviewed
{
	SCDateTime DateTime;// UTC
	double Price = 0;
	double Volume = 0;
	double Bid = 0;
	double Ask = 0;
	double BidSize = 0;
	double AskSize = 0;
	double TotalBidDepth = 0;
	double TotalAskDepth = 0;

	//This will always be a value >= 1.  It is unlikely to wrap around, but it could. It will never be 0.
	uint32_t Sequence = 0;

	int8_t UnbundledTradeIndicator = 0;
	int8_t Type = 0;
	int16_t TradeIndicator = 0;// 'O'= Odd Lot Trade, 'A'= Alternative Display Facility Trade
	uint16_t NumberOfTrades = 0;// Used for combining multiple Time and Sales records into one. Otherwise, will be 0.

	s_TimeAndSales& operator *= (const double Multiplier)
	{
		SetPrice(GetPrice() * Multiplier);
		SetBid(GetBid() * Multiplier);
		SetAsk(GetAsk() * Multiplier);

		return *this;
	}

	void Clear()
	{
		*this = s_TimeAndSales();
	}

	uint8_t operator < (const s_TimeAndSales&  Right) const
	{
		return  Sequence < Right.Sequence;
	}

	double GetPriceOrBidAsk() const
	{
		if (GetPrice() != 0)
			return GetPrice();

		if (GetBid() != 0 && GetAsk() != 0)
			return (GetBid() + GetAsk()) / 2.0;

		if (GetBid() != 0)
			return GetBid();

		return GetAsk();
	}

	/*======================================================================*/
	double GetPrice() const
	{
		return Price;
	}

	void SetPrice(double Value)
	{
		Price = Value;
	}

	/*======================================================================*/
	double GetVolume() const
	{
		return Volume;
	}

	void SetVolume(double Value)
	{
		Volume = Value;
	}

	void AddVolume(double Value)
	{
		Volume += Value;
	}

	/*======================================================================*/
	double GetBid() const
	{
		return Bid;
	}

	void SetBid(double Value)
	{
		Bid = Value;
	}

	void AddBid(double Value)
	{
		Bid += Value;
	}

	/*======================================================================*/
	double GetAsk() const
	{
		return Ask;
	}

	void SetAsk(double Value)
	{
		Ask = Value;
	}

	void AddAsk(double Value)
	{
		Ask += Value;
	}

	/*======================================================================*/
	double GetBidSize() const
	{
		return BidSize;
	}

	void SetBidSize(double Value)
	{
		BidSize = Value;
	}

	void AddBidSize(double Value)
	{
		BidSize += Value;
	}

	/*======================================================================*/
	double GetAskSize() const
	{
		return AskSize;
	}

	void SetAskSize(double Value)
	{
		AskSize = Value;
	}

	void AddAskSize(double Value)
	{
		AskSize += Value;
	}

	/*======================================================================*/
	double GetTotalBidDepth() const
	{
		return TotalBidDepth;
	}

	void SetTotalBidDepth(double Value)
	{
		TotalBidDepth = Value;
	}

	void AddTotalBidDepth(double Value)
	{
		TotalBidDepth += Value;
	}

	/*======================================================================*/
	double GetTotalAskDepth() const
	{
		return TotalAskDepth;
	}

	void SetTotalAskDepth(double Value)
	{
		TotalAskDepth = Value;
	}

	void AddTotalAskDepth(double Value)
	{
		TotalAskDepth += Value;
	}

};

class c_SCTimeAndSalesArray// Reviewed
{
	private:

	protected:
		const int m_Version = 1;
		s_TimeAndSales* m_p_Data = nullptr;
		unsigned int m_MaxSize = 0;
		unsigned int m_NextIndex = 0;
		int m_StartAtNext = 0;

	public:
		/*==================================================================*/
		c_SCTimeAndSalesArray()
		{
		}

		/*==================================================================*/
		~c_SCTimeAndSalesArray()
		{
		}

		/*==================================================================*/
		//Thread safe as long as an instance of this object is only used by one thread at a time.
		int IsCreated() const
		{
			return (m_p_Data != nullptr) ? 1 : 0;
		}

		/*==================================================================*/
		unsigned int MaxSize() const
		{
			return m_MaxSize;
		}

		/*==================================================================*/
		unsigned int Size() const
		{
			if (m_p_Data == nullptr)
				return 0;

			if (m_StartAtNext)
				return m_MaxSize;  // Using the full buffer
			else
				return m_NextIndex;  // Using only up to m_NextIndex
		}

		/*====================================================================
			This function is for backwards compatibility.
		--------------------------------------------------------------------*/
		unsigned int GetArraySize() const
		{
			return Size();
		}

		/*====================================================================
			The oldest element is at index 0, and the newest element is at
			index Size()-1.
		--------------------------------------------------------------------*/
		const s_TimeAndSales& operator [] (unsigned int Index) const
		{
			static s_TimeAndSales DefaultElement;

			if (m_p_Data == nullptr)
				return DefaultElement;

			if (Index >= Size())
				return DefaultElement;

			// Translate the index
			if (m_StartAtNext)
			{
				Index += m_NextIndex;

				if (Index >= m_MaxSize)
					Index -= m_MaxSize;
			}

			return m_p_Data[Index];
		}

		/*====================================================================
			This does not copy the data, it just copies the pointer from the
			given Time and Sales array.
		--------------------------------------------------------------------*/
		c_SCTimeAndSalesArray& operator = (const c_SCTimeAndSalesArray& Rhs)
		{
			if (&Rhs == this)
				return *this;

			m_p_Data = Rhs.m_p_Data;
			m_MaxSize = Rhs.m_MaxSize;
			m_NextIndex = Rhs.m_NextIndex;
			m_StartAtNext = Rhs.m_StartAtNext;

			return *this;
		}

		uint8_t IsRecordIndexTrade (unsigned int Index)
		{
			return (operator[](Index).Type == SC_TS_ASK  || operator[](Index).Type  == SC_TS_BID );
		}

		SCDateTimeMS GetDateTimeOfLastTradeRecord()
		{
			unsigned int ArraySize = Size();
			if (ArraySize == 0)
				return SCDateTimeMS();

			for (unsigned int RecordIndex = ArraySize - 1; RecordIndex >= 0; RecordIndex--)
			{
				if (IsRecordIndexTrade(RecordIndex))
					return operator[](RecordIndex).DateTime;

				if (RecordIndex == 0)  // Addition check to prevent wrapping
					break;
			}

			return SCDateTimeMS();
		}

		const uint32_t GetIndexOfLessEqualRecordAtDateTime(const SCDateTimeMS& SearchDateTime) const
		{
			if (Size() == 0)
				return 0;

			//Perform binary search using operator[] to locate search date-time
			//Elements are in time-ascending order

			unsigned int IndexUpper = 0;
			unsigned int IndexLower = IndexUpper;
			unsigned int Count = Size();

			while (Count > 0)
			{
				const unsigned int Step = Count / 2;
				const unsigned int TestIndex = IndexUpper + Step;

				if (operator[](TestIndex).DateTime <= SearchDateTime)
				{
					IndexLower = TestIndex;
					IndexUpper = TestIndex + 1;
					Count -= Step + 1;
				}
				else
				{
					Count = Step;
				}
			}

			return IndexLower;
		}

		const s_TimeAndSales& GetLessEqualRecordAtDateTime(const SCDateTimeMS& SearchDateTime) const
		{
			static s_TimeAndSales DefaultElement;

			if (Size() == 0)
				return DefaultElement;

			uint32_t FoundIndex = GetIndexOfLessEqualRecordAtDateTime(SearchDateTime);

			return operator[](FoundIndex);
		}

		uint32_t GetRecordIndexAtGreaterThanSequenceNumber(uint32_t SequenceNumber) const
		{
			/* This function needs to perform a fast binary search of the c_SCTimeAndSalesArray
			container and return the index of the record with a sequence number greater than
			the given SequenceNumber.
			Keep in mind that  the member variables m_NextIndex, m_StartAtNext indicate what
			the first record is in the array.
			std::upper_bound  cannot be used unless we implement forward iterators on this class.
			Return -1 if the array is empty.
			If the first array element has a sequence number greater than SequenceNumber, then return 0.
			If the last array element has a sequence number less than SequenceNumber, then return the size of the array - 1.
			*/

			if (Size() == 0)
				return -1;

			if (SequenceNumber == 0)
				return 0;

			unsigned int IndexUpper = 0;
			unsigned int Count = Size();

			while (Count > 0)
			{
				const unsigned int Step = Count >> 1;
				const unsigned int TestIndex = IndexUpper + Step;

				if (operator[](TestIndex).Sequence > SequenceNumber)
				{
					Count = Step;
				}
				else
				{
					IndexUpper = TestIndex + 1;
					Count -= Step + 1;
				}

			}

			if (IndexUpper >= Size())
				IndexUpper = Size() - 1;

			return IndexUpper;
		}

		uint32_t GetSequenceNumberOfLastElement() const
		{
			uint32_t ArraySize = Size();

			if (ArraySize == 0)
				return 0;

			return operator[](ArraySize - 1).Sequence;
		}

		void ValidateAndCorrectPriorSequenceNumber(uint32_t& r_PriorSequenceNumber) const
		{
			//There has either been a sequence number wrap or reset back to 0 so we need to consider that.  Otherwise, we create a condition, where we do not process new time and sales data. 

			if (r_PriorSequenceNumber > GetSequenceNumberOfLastElement())
			{
				//CommonAddMessageToLog("Prior Time Sales sequence number reset", false);

				r_PriorSequenceNumber = 0;
			}
		}
};



/*==========================================================================*/
// This structure is used by user compiled code and new members must always be at the end and must be version checked before accessed.
class s_UseTool// Reviewed
{
public:
	static const int DEFAULT_COLOR_VALUE = 0xFF000000;

private:
	uint32_t Version = SC_DLL_VERSION;

public:

	DrawingTypeEnum DrawingType = DRAWING_UNKNOWN;
	int AddMethod = UTAM_ADD_OR_ADJUST;
	int ChartNumber = 0;
	int LineNumber = -1;
	int AddAsUserDrawnDrawing = 0;
	int UseToolConfigNum = -1;
	int Region = -1;
	uint32_t Color = DEFAULT_COLOR_VALUE;
	uint32_t SecondaryColor = DEFAULT_COLOR_VALUE;
	int LineWidth = 0xffff;
	SubgraphLineStyles LineStyle = LINESTYLE_UNSET;
	int TransparencyLevel = -1;

	int AssociatedStudyID = 0;
	SCString Symbol;
	SCString SourceChartbook;
	int8_t AdvancedCustomStudyAdded = 0;

	t_ChartArrayDataType BeginValue = MIN_CHART_DATA_VALUE;
	SCDateTimeMS BeginDateTime;
	int32_t BeginIndex = -1;
	t_ChartArrayDataType EndValue = MIN_CHART_DATA_VALUE;
	SCDateTimeMS EndDateTime;
	int32_t EndIndex = -1;	
	t_ChartArrayDataType ThirdValue = MIN_CHART_DATA_VALUE;
	SCDateTimeMS ThirdDateTime;
	int32_t ThirdIndex = -1;
	t_ChartArrayDataType FourthValue = MIN_CHART_DATA_VALUE;
	SCDateTimeMS FourthDateTime;
	int32_t FourthIndex = -1;

	int8_t UseRelativeVerticalValues = -1;
	int8_t UseHighResolutionForWindowRelativeCoordinates = 0;

	t_ChartArrayDataType RetracementLevels[ACSIL_DRAWING_MAX_LEVELS] = {};
	int8_t LevelShowState[ACSIL_DRAWING_MAX_LEVELS] = {};
	uint32_t LevelColor[ACSIL_DRAWING_MAX_LEVELS] = {};
	int LevelWidth[ACSIL_DRAWING_MAX_LEVELS] = {};
	int LevelStyle[ACSIL_DRAWING_MAX_LEVELS] = {};  // SubgraphLineStyles

	SCString Text;
	uint32_t TextColor = DEFAULT_COLOR_VALUE;
	uint32_t FontBackColor = DEFAULT_COLOR_VALUE;
	SCString FontFace;
	int FontSize = -1;
	int16_t FontBold = -1;
	int16_t FontItalic = -1;
	int16_t FontUnderline = -1;
	int TextAlignment = -1;

	int16_t NumCycles = -1;
	t_ChartArrayDataType ExtendMultiplier = -1;

	int8_t FixedSizeArrowHead = -1;
	//Can either be 'arrow head length in pixels' (FixedSizeArrowHead > 0), or 'line to arrow head ratio'
	t_ChartArrayDataType ArrowHeadSize = -MAX_CHART_DATA_VALUE;

	int MarkerType = -1;
	int MarkerSize = -1;

	int8_t ExtendLeft = -1;
	int8_t ExtendRight = -1;

	int8_t ShowBeginMark = -1;
	int8_t ShowEndMark = -1;
	int8_t IsSelected = 0;
	int8_t ReverseTextColor = -1;

	int8_t SquareEdge = -1;

	int8_t DisplayHorizontalLineValue = -1;
	int8_t ShowTickDifference = -1;
	int8_t ShowCurrencyValue = -1;
	int8_t ShowPriceDifference = -1;
	int8_t ShowPercentChange = -1;
	int8_t ShowTimeDifference = -1;
	int8_t ShowNumberOfBars = -1;
	int8_t ShowAngle = -1;
	int8_t ShowEndPointPrice = -1;
	int8_t MultiLineLabel = -1;

	int8_t ShowEndPointDateTime = -1;
	int8_t ShowEndPointDate = -1;
	int8_t ShowEndPointTime = -1;

	int8_t ShowPercent = -1;
	int8_t ShowPrice = -1;
	int8_t RoundToTickSize = -1;

	int8_t UseBarSpacingForMarkerSize = -1;

	int8_t TimeExpVerticals = -1;
	int8_t TimeExpTopLabel1 = -1;
	int8_t TimeExpTopLabel2 = -1;
	int8_t TimeExpBottomLabel1 = -1;
	int8_t TimeExpBottomLabel2 = -1;
	int8_t TimeExpBasedOnTime = -1;

	int8_t TransparentLabelBackground = -1;

	int8_t ShowVolume = -1;
	int8_t DrawFromEnd = -1;
	int8_t DrawUnderneathMainGraph = -1;

	int8_t ShowLabels = -1;
	int8_t ShowLabelsAtEnd = -1;
	int8_t AllLevelsSameColorStyle = -1;

	int8_t ShowAskBidDiffVolume = -1;

	int8_t FlatEdge = -1;

	int8_t DrawWithinRegion = -1;

	int8_t VerticalText = -1;
	int8_t CenterText = -1;
	int8_t CenterPriceLabels = -1;

	int8_t NoVerticalOutline = -1;

	int8_t AllowSaveToChartbook = -1;

	int8_t HideDrawing = -1;

	int8_t ClearExistingText = 0;

	int8_t LockDrawing = -1;

	int8_t DrawOutlineOnly = -1;

	int8_t DrawMidline = -1;

	int8_t AllowCopyToOtherCharts = -1;

	int8_t DrawTextAtEnd = -1;
	int8_t ShowNumberOfTrades = -1;
	int8_t SplitTextToOppositeSide = -1;
	int8_t IgnoreSlopeInCalculations = -1;	//Calculator
	int8_t ShowArrowAtEndPoint = -1; 	//Calculator
	int8_t ShowMiddlePointPrice = -1;	//Rectangle

	// Note: When adding new members, remember to update CopyAndUpdateUseToolStruct function.


	s_UseTool()
	{
		for (int Index = 0; Index < ACSIL_DRAWING_MAX_LEVELS; ++Index)
		{
			RetracementLevels[Index] = -MAX_CHART_DATA_VALUE;
			LevelColor[Index] = DEFAULT_COLOR_VALUE;
			LevelStyle[Index] = LINESTYLE_UNSET;
			LevelWidth[Index] = -1;
			LevelShowState[Index] = -1;
		}
	}

		void Clear()
		{
			// Must consider that this function can be called using a new version of this function on an  older instance of the structure. Therefore version checks are necessary. This is also why there is member by member resetting.

			const s_UseTool DefaultUseTool;

			DrawingType = DefaultUseTool.DrawingType;
			AddMethod = DefaultUseTool.AddMethod;
			ChartNumber = DefaultUseTool.ChartNumber;
			LineNumber = DefaultUseTool.LineNumber;
			AddAsUserDrawnDrawing = DefaultUseTool.AddAsUserDrawnDrawing;
			UseToolConfigNum = DefaultUseTool.UseToolConfigNum;
			Region = DefaultUseTool.Region;
			Color = DefaultUseTool.Color;
			SecondaryColor = DefaultUseTool.SecondaryColor;
			LineWidth = DefaultUseTool.LineWidth;
			LineStyle = DefaultUseTool.LineStyle;
			TransparencyLevel = DefaultUseTool.TransparencyLevel;

			AssociatedStudyID = DefaultUseTool.AssociatedStudyID;
			Symbol = DefaultUseTool.Symbol;
			SourceChartbook = DefaultUseTool.SourceChartbook;
			AdvancedCustomStudyAdded = DefaultUseTool.AdvancedCustomStudyAdded;

			BeginValue = DefaultUseTool.BeginValue;
			BeginDateTime = DefaultUseTool.BeginDateTime;
			BeginIndex = DefaultUseTool.BeginIndex;
			EndValue = DefaultUseTool.EndValue;
			EndDateTime = DefaultUseTool.EndDateTime;
			EndIndex = DefaultUseTool.EndIndex;
			ThirdValue = DefaultUseTool.ThirdValue;
			ThirdDateTime = DefaultUseTool.ThirdDateTime;
			ThirdIndex = DefaultUseTool.ThirdIndex;
			FourthValue = DefaultUseTool.FourthValue;
			FourthDateTime = DefaultUseTool.FourthDateTime;
			FourthIndex = DefaultUseTool.FourthIndex;

			UseRelativeVerticalValues = DefaultUseTool.UseRelativeVerticalValues;
			UseHighResolutionForWindowRelativeCoordinates = DefaultUseTool.UseHighResolutionForWindowRelativeCoordinates;

			Text = DefaultUseTool.Text;
			TextColor = DefaultUseTool.TextColor;
			FontBackColor = DefaultUseTool.FontBackColor;
			FontFace = DefaultUseTool.FontFace;
			FontSize = DefaultUseTool.FontSize;
			FontBold = DefaultUseTool.FontBold;
			FontItalic = DefaultUseTool.FontItalic;
			FontUnderline = DefaultUseTool.FontUnderline;
			TextAlignment = DefaultUseTool.TextAlignment;

			NumCycles = DefaultUseTool.NumCycles;
			ExtendMultiplier = DefaultUseTool.ExtendMultiplier;
			FixedSizeArrowHead = DefaultUseTool.FixedSizeArrowHead;
			ArrowHeadSize = DefaultUseTool.ArrowHeadSize;

			MarkerType = DefaultUseTool.MarkerType;
			MarkerSize = DefaultUseTool.MarkerSize;

			ExtendLeft = DefaultUseTool.ExtendLeft;
			ExtendRight = DefaultUseTool.ExtendRight;

			ShowBeginMark = DefaultUseTool.ShowBeginMark;
			ShowEndMark = DefaultUseTool.ShowEndMark;
			IsSelected = DefaultUseTool.IsSelected;
			ReverseTextColor = DefaultUseTool.ReverseTextColor;

			SquareEdge = DefaultUseTool.SquareEdge;

			DisplayHorizontalLineValue = DefaultUseTool.DisplayHorizontalLineValue;
			ShowTickDifference = DefaultUseTool.ShowTickDifference;
			ShowCurrencyValue = DefaultUseTool.ShowCurrencyValue;
			ShowPriceDifference = DefaultUseTool.ShowPriceDifference;
			ShowPercentChange = DefaultUseTool.ShowPercentChange;
			ShowTimeDifference = DefaultUseTool.ShowTimeDifference;
			ShowNumberOfBars = DefaultUseTool.ShowNumberOfBars;
			ShowAngle = DefaultUseTool.ShowAngle;
			ShowEndPointPrice = DefaultUseTool.ShowEndPointPrice;
			MultiLineLabel = DefaultUseTool.MultiLineLabel;

			ShowEndPointDateTime = DefaultUseTool.ShowEndPointDateTime;
			ShowEndPointDate = DefaultUseTool.ShowEndPointDate;
			ShowEndPointTime = DefaultUseTool.ShowEndPointTime;

			ShowPercent = DefaultUseTool.ShowPercent;
			ShowPrice = DefaultUseTool.ShowPrice;
			RoundToTickSize = DefaultUseTool.RoundToTickSize;

			UseBarSpacingForMarkerSize = DefaultUseTool.UseBarSpacingForMarkerSize;

			TimeExpVerticals = DefaultUseTool.TimeExpVerticals;
			TimeExpTopLabel1 = DefaultUseTool.TimeExpTopLabel1;
			TimeExpTopLabel2 = DefaultUseTool.TimeExpTopLabel2;
			TimeExpBottomLabel1 = DefaultUseTool.TimeExpBottomLabel1;
			TimeExpBottomLabel2 = DefaultUseTool.TimeExpBottomLabel2;
			TimeExpBasedOnTime = DefaultUseTool.TimeExpBasedOnTime;

			TransparentLabelBackground = DefaultUseTool.TransparentLabelBackground;

			ShowVolume = DefaultUseTool.ShowVolume;
			DrawFromEnd = DefaultUseTool.DrawFromEnd;
			DrawUnderneathMainGraph = DefaultUseTool.DrawUnderneathMainGraph;

			ShowLabels = DefaultUseTool.ShowLabels;
			ShowLabelsAtEnd = DefaultUseTool.ShowLabelsAtEnd;
			AllLevelsSameColorStyle = DefaultUseTool.AllLevelsSameColorStyle;

			ShowAskBidDiffVolume = DefaultUseTool.ShowAskBidDiffVolume;

			FlatEdge = DefaultUseTool.FlatEdge;

			DrawWithinRegion = DefaultUseTool.DrawWithinRegion;

			VerticalText = DefaultUseTool.VerticalText;
			CenterText = DefaultUseTool.CenterText;
			CenterPriceLabels = DefaultUseTool.CenterPriceLabels;

			NoVerticalOutline = DefaultUseTool.NoVerticalOutline;

			AllowSaveToChartbook = DefaultUseTool.AllowSaveToChartbook;

			HideDrawing = DefaultUseTool.HideDrawing;

			ClearExistingText = DefaultUseTool.ClearExistingText;

			LockDrawing = DefaultUseTool.LockDrawing;

			DrawOutlineOnly = DefaultUseTool.DrawOutlineOnly;

			DrawMidline = DefaultUseTool.DrawMidline;

			AllowCopyToOtherCharts = DefaultUseTool.AllowCopyToOtherCharts;

			DrawTextAtEnd = DefaultUseTool.DrawTextAtEnd;
			ShowNumberOfTrades = DefaultUseTool.ShowNumberOfTrades;
			SplitTextToOppositeSide = DefaultUseTool.SplitTextToOppositeSide;
			IgnoreSlopeInCalculations = DefaultUseTool.IgnoreSlopeInCalculations;	//Calculator
			ShowArrowAtEndPoint = DefaultUseTool.ShowArrowAtEndPoint; 	//Calculator
			ShowMiddlePointPrice = DefaultUseTool.ShowMiddlePointPrice;	//Rectangle

			for (int LevelIndex = 0; LevelIndex < ACSIL_DRAWING_MAX_LEVELS; LevelIndex++)
			{
				RetracementLevels[LevelIndex] = DefaultUseTool.RetracementLevels[LevelIndex];
				LevelColor[LevelIndex] = DefaultUseTool.LevelColor[LevelIndex];
				LevelStyle[LevelIndex] = DefaultUseTool.LevelStyle[LevelIndex];
				LevelWidth[LevelIndex] = DefaultUseTool.LevelWidth[LevelIndex];
				LevelShowState[LevelIndex] = DefaultUseTool.LevelShowState[LevelIndex];
			}


		}

		unsigned int GetVersion() const
		{
			return Version;
		}
};


/*==========================================================================*/
struct s_ACSTradeStatistics// Reviewed
{
	static const int CURRENT_TRADESTATS_VERSION = 3;

	double ClosedProfit = 0;
	double ClosedLoss = 0;

	double TotalCommission = 0;

	double MaximumRunup = 0;
	double MaximumDrawdown = 0;

	double MaximumTradeRunup = 0;
	double MaximumTradeDrawdown = 0;
	double MaximumOpenPositionProfit = 0;
	double MaximumOpenPositionLoss = 0;
	int TotalWinningTrades = 0;
	int TotalLosingTrades = 0;
	int TotalLongTrades = 0;
	int TotalShortTrades = 0;

	double TotalWinningQuantity = 0;
	double TotalLosingQuantity = 0;
	double TotalFilledQuantity = 0;
	double LargestTradeQuantity = 0;

	double LargestWinningTrade = 0;
	double LargestLosingTrade = 0;
	int	TimeInWinningTrades = 0;
	int	TimeInLosingTrades = 0;

	int	MaxConsecutiveWinners = 0;
	int	MaxConsecutiveLosers = 0;
	
	const int Version = CURRENT_TRADESTATS_VERSION;
	double LastTradeProfitLoss = 0;
	double LastTradeQuantity = 0;
	SCDateTime LastFillDateTime;
	SCDateTime LastEntryDateTime;
	SCDateTime LastExitDateTime;

	double TotalBuyQuantity = 0;
	double TotalSellQuantity = 0;

	double ClosedProfitLoss() const
	{
		return ClosedProfit + ClosedLoss;
	}

	double ProfitFactor() const
	{
		return ClosedLoss == 0 ? 0 : fabs(ClosedProfit / ClosedLoss);
	}

	int TotalTrades() const
	{
		return TotalWinningTrades + TotalLosingTrades;
	}

	double TotalPercentProfitable() const
	{
		return TotalTrades() == 0 ? 0 : static_cast<double>(TotalWinningTrades) / static_cast<double>(TotalTrades());
	}

	double TotalClosedQuantity() const
	{
		return TotalWinningQuantity + TotalLosingQuantity;
	}

	double AvgQuantityPerTrade() const
	{
		return TotalTrades() == 0 ? 0 : static_cast<double>(TotalClosedQuantity()) / static_cast<double>(TotalTrades());
	}

	double AvgQuantityPerWinningTrade() const
	{
		return TotalWinningTrades == 0 ? 0 : static_cast<double>(TotalWinningQuantity) / static_cast<double>(TotalWinningTrades);
	}

	double AvgQuantityPerLosingTrade() const
	{
		return TotalLosingTrades == 0 ? 0 : static_cast<double>(TotalLosingQuantity) / static_cast<double>(TotalLosingTrades);
	}

	double AvgProfitLoss() const
	{
		return TotalTrades() == 0 ? 0 : ClosedProfitLoss() / TotalTrades();
	}

	double AvgProfit() const
	{
		return TotalWinningTrades == 0 ? 0 : ClosedProfit / TotalWinningTrades;
	}

	double AvgLoss() const
	{
		return TotalLosingTrades == 0 ? 0 : ClosedLoss / TotalLosingTrades;
	}

	double AvgProfitFactor() const 
	{
		return AvgLoss() == 0 ? 0 : fabs(AvgProfit() / AvgLoss());
	}

	double LargestWinnerPercentOfProfit() const
	{
		return ClosedProfit == 0 ? 0 : LargestWinningTrade / ClosedProfit;
	}

	double LargestLoserPercentOfLoss() const
	{
		return ClosedLoss == 0 ? 0 : fabs(LargestLosingTrade / ClosedLoss);
	}

	int TimeInTrades() const
	{
		return TimeInWinningTrades + TimeInLosingTrades;
	}

	int AvgTimeInTrade() const
	{
		return TotalTrades() == 0 ? 0 : TimeInTrades() / TotalTrades();
	}

	int AvgTimeInWinningTrade() const
	{
		return TotalWinningTrades == 0 ? 0 : TimeInWinningTrades / TotalWinningTrades;
	}

	int AvgTimeInLosingTrade() const
	{
		return TotalLosingTrades == 0 ? 0 : TimeInLosingTrades / TotalLosingTrades;
	}

	void Clear()
	{
		ClosedProfit = 0;
		ClosedLoss = 0;
		TotalCommission = 0;
		MaximumRunup = 0;
		MaximumDrawdown = 0;
		MaximumTradeRunup = 0;
		MaximumTradeDrawdown = 0;
		MaximumOpenPositionProfit = 0;
		MaximumOpenPositionLoss = 0;
		TotalWinningTrades = 0;
		TotalLosingTrades = 0;
		TotalLongTrades = 0;
		TotalShortTrades = 0;
		TotalWinningQuantity = 0;
		TotalLosingQuantity = 0;
		TotalFilledQuantity = 0;
		LargestTradeQuantity = 0;
		LargestWinningTrade = 0;
		LargestLosingTrade = 0;
		TimeInWinningTrades = 0;
		TimeInLosingTrades = 0;
		MaxConsecutiveWinners = 0;
		MaxConsecutiveLosers = 0;
		LastTradeProfitLoss = 0;
		LastTradeQuantity = 0;
		LastFillDateTime.Clear();
		LastEntryDateTime.Clear();
		LastExitDateTime.Clear();
		TotalBuyQuantity = 0;
		TotalSellQuantity = 0;
	}
};


/*==========================================================================*/
struct s_ACSTrade// Reviewed
{
	static const int CURRENT_VERSION = 2;

	const int Version = CURRENT_VERSION;

	SCDateTime OpenDateTime;
	SCDateTime CloseDateTime;
	int TradeType = 0; // +1=long, -1=short
	double TradeQuantity = 0;
	double MaxClosedQuantity = 0;// Max closed quantity.
	double MaxOpenQuantity = 0;
	double EntryPrice = 0;
	double ExitPrice = 0;
	double TradeProfitLoss = 0;
	double MaximumOpenPositionLoss = 0;
	double MaximumOpenPositionProfit = 0;
	double FlatToFlatMaximumOpenPositionProfit = 0;
	double FlatToFlatMaximumOpenPositionLoss = 0;
	double Commission = 0;
	
	int IsTradeClosed = 0;
	
	SCString Note;

	uint64_t EntryInternalOrderID = 0;
	uint64_t ExitInternalOrderID = 0;

	s_ACSTrade()
	{

	}

	void Clear()
	{
		OpenDateTime.Clear();
		CloseDateTime.Clear();
		TradeType = 0; 
		TradeQuantity = 0;
		MaxClosedQuantity = 0;
		MaxOpenQuantity = 0;
		EntryPrice = 0;
		ExitPrice = 0;

		TradeProfitLoss = 0;
		MaximumOpenPositionLoss = 0;
		MaximumOpenPositionProfit = 0;
		FlatToFlatMaximumOpenPositionProfit = 0;
		FlatToFlatMaximumOpenPositionLoss = 0;
		Commission = 0;

		IsTradeClosed = 0;

		Note.Clear();

		EntryInternalOrderID = 0;
		ExitInternalOrderID = 0;

		// Check Version for new added members before accessing them
	}
};

/*==========================================================================*/
struct s_ACSOrderFillData// Reviewed
{
	static const int CURRENT_SC_ORDER_FILL_DATA_VERSION = 5;

	int	Version = CURRENT_SC_ORDER_FILL_DATA_VERSION;

	SCString Symbol;
	SCString TradeAccount;
	int IsSimulated = 0;
	t_InternalOrderIDType InternalOrderID = 0;
	SCDateTimeMS FillDateTime;	// Adjusted to chart time zone
	BuySellEnum	BuySell = BSE_UNDEFINED;
	double Quantity = 0;
	double FillPrice = 0.0;

	SCString FillExecutionServiceID;

	double TradePositionQuantity = 0;

	SCString OrderActionSource;
	SCString Note;
	SCString ServiceOrderID = 0;

	void Clear()
	{
		Symbol.Clear();
		TradeAccount.Clear();
		IsSimulated = 0;
		InternalOrderID = 0;
		FillDateTime.Clear();	// Adjusted to chart time zone
		BuySell = BSE_UNDEFINED;
		Quantity = 0;
		FillPrice = 0.0;

		FillExecutionServiceID.Clear();

		TradePositionQuantity = 0;

		OrderActionSource.Clear();
		Note.Clear();
		ServiceOrderID = 0;
	}

	uint8_t operator < (const s_ACSOrderFillData& RightValue) const
	{
		return FillDateTime < RightValue.FillDateTime;
	}
};

typedef s_ACSOrderFillData s_SCOrderFillData;

/*==========================================================================*/
//This supports the entry of a single order. Or a parent order and its Attached Orders (up to 8 pairs Target/Stop). Or an OCO order (2 orders) and optionally with Attached Orders for each OCO order.
struct s_ACSNewOrder// Reviewed
{
	static const int CURRENT_SC_NEW_ORDER_VERSION = 19;

	const int Version = CURRENT_SC_NEW_ORDER_VERSION;

	SCString Symbol;
	SCString TradeAccount;
	int OrderType = SCT_ORDERTYPE_MARKET;

	double OrderQuantity = 0;

	double Price1 = DBL_MAX;
	double Price2 = DBL_MAX;

	uint64_t InternalOrderID = 0;
	uint64_t InternalOrderID2 = 0;

	SCString TextTag;
	SCTimeInForceEnum TimeInForce = SCT_TIF_DAY;
	SCTimeInForceEnum AttachedOrdersTimeInForce = SCT_TIF_GOOD_TILL_CANCELED;

	double MaximumChaseAsPrice = 0.0;	

	double StopLimitOrderLimitOffset = DBL_MAX;
	double StopLimitOrderLimitOffsetForAttachedOrders = DBL_MAX;

	int SubmitAsHeldOrder = 0;

	uint8_t Reserve[128] = {};// For future use

	struct s_MoveToBreakEven
	{
		int Type = MOVETO_BE_ACTION_TYPE_NONE;
		int BreakEvenLevelOffsetInTicks = 0;
		int TriggerOffsetInTicks = 0;
		int TriggerOCOGroup = 0;
		uint8_t Reserve[64] = {};// For future use
	};

	//References for back compatibility with old structure design
	int& AttachedOrderTarget1Type;
	int& AttachedOrderTarget2Type;
	int& AttachedOrderTarget3Type;
	int& AttachedOrderTarget4Type;
	int& AttachedOrderTarget5Type;
	double& Target1Offset;
	double& Target2Offset;
	double& Target3Offset;
	double& Target4Offset;
	double& Target5Offset;
	double& Target1Price;
	double& Target2Price;
	double& Target3Price;
	double& Target4Price;
	double& Target5Price;
	uint64_t& Target1InternalOrderID;
	uint64_t& Target2InternalOrderID;
	uint64_t& Target3InternalOrderID;
	uint64_t& Target4InternalOrderID;
	uint64_t& Target5InternalOrderID;

	int& AttachedOrderStop1Type;
	int& AttachedOrderStop2Type;
	int& AttachedOrderStop3Type;
	int& AttachedOrderStop4Type;
	int& AttachedOrderStop5Type;
	double& Stop1Offset;
	double& Stop2Offset;
	double& Stop3Offset;
	double& Stop4Offset;
	double& Stop5Offset;
	double& Stop1Price;
	double& Stop2Price;
	double& Stop3Price;
	double& Stop4Price;
	double& Stop5Price;
	uint64_t& Stop1InternalOrderID;
	uint64_t& Stop2InternalOrderID;
	uint64_t& Stop3InternalOrderID;
	uint64_t& Stop4InternalOrderID;
	uint64_t& Stop5InternalOrderID;

	double& AttachedOrderStop1_TriggeredTrailStopTriggerPriceOffset;//AttachedOrders[0].AttachedOrderStop_TriggeredTrailStopTriggerPriceOffset
	double& AttachedOrderStop2_TriggeredTrailStopTriggerPriceOffset;
	double& AttachedOrderStop3_TriggeredTrailStopTriggerPriceOffset;
	double& AttachedOrderStop4_TriggeredTrailStopTriggerPriceOffset;
	double& AttachedOrderStop5_TriggeredTrailStopTriggerPriceOffset;

	double& AttachedOrderStop1_TriggeredTrailStopTrailPriceOffset;//AttachedOrders[0].AttachedOrderStop_TriggeredTrailStopTrailPriceOffset
	double& AttachedOrderStop2_TriggeredTrailStopTrailPriceOffset;
	double& AttachedOrderStop3_TriggeredTrailStopTrailPriceOffset;
	double& AttachedOrderStop4_TriggeredTrailStopTrailPriceOffset;
	double& AttachedOrderStop5_TriggeredTrailStopTrailPriceOffset;

	double& TrailStopStepPriceAmount;//AttachedOrders[0].TrailStopStepPriceAmount

	double& TriggeredTrailStopTriggerPriceOffset;//AttachedOrders[0].TriggeredTrailStopTriggerPriceOffset

	double& TriggeredTrailStopTrailPriceOffset;//AttachedOrders[0].TriggeredTrailStopTrailPriceOffset

	double& QuantityTriggeredAttachedStop_QuantityForTrigger;//AttachedOrders[0].QuantityTriggeredAttachedStop_QuantityForTrigger

	double& TriggeredLimitOrStopAttachedOrderTriggerOffset;//AttachedOrders[0].TriggeredLimitOrStopAttachedOrderTriggerOffset

	double& OCOGroup1Quantity;//AttachedOrders[0].OCOGroupQuantity
	double& OCOGroup2Quantity;
	double& OCOGroup3Quantity;
	double& OCOGroup4Quantity;
	double& OCOGroup5Quantity;

	double& Target1Offset_2;//AttachedOrders[0].TargetOffset_2
	double& Target2Offset_2;
	double& Target3Offset_2;
	double& Target4Offset_2;
	double& Target5Offset_2;

	double& Target1Price_2;//AttachedOrders[0].TargetPrice_2
	double& Target2Price_2;
	double& Target3Price_2;
	double& Target4Price_2;
	double& Target5Price_2;

	uint64_t& Target1InternalOrderID_2;//AttachedOrders[0].TargetInternalOrderID_2
	uint64_t& Target2InternalOrderID_2;
	uint64_t& Target3InternalOrderID_2;
	uint64_t& Target4InternalOrderID_2;
	uint64_t& Target5InternalOrderID_2;

	double& Stop1Offset_2;//AttachedOrders[0].StopOffset_2
	double& Stop2Offset_2;
	double& Stop3Offset_2;
	double& Stop4Offset_2;
	double& Stop5Offset_2;

	double& Stop1Price_2;//AttachedOrders[0].StopPrice_2
	double& Stop2Price_2;
	double& Stop3Price_2;
	double& Stop4Price_2;
	double& Stop5Price_2;

	uint64_t& Stop1InternalOrderID_2;//AttachedOrders[0].StopInternalOrderID_2
	uint64_t& Stop2InternalOrderID_2;
	uint64_t& Stop3InternalOrderID_2;
	uint64_t& Stop4InternalOrderID_2;
	uint64_t& Stop5InternalOrderID_2;

	int& AttachedOrderStopAllType;//AttachedOrders[ALL_OCO_GROUPS].AttachedOrderStopType
	double& StopAllOffset;//AttachedOrders[ALL_OCO_GROUPS].StopOffset
	double& StopAllPrice;//AttachedOrders[ALL_OCO_GROUPS].StopPrice
	uint64_t& StopAllInternalOrderID;//AttachedOrders[ALL_OCO_GROUPS].StopInternalOrderID
	double& StopAllOffset_2;//AttachedOrders[ALL_OCO_GROUPS].StopOffset_2
	double& StopAllPrice_2;//AttachedOrders[ALL_OCO_GROUPS].StopPrice_2
	uint64_t& StopAllInternalOrderID_2;//AttachedOrders[ALL_OCO_GROUPS].StopInternalOrderID_2

	double& AttachedOrderMaximumChase;

	s_MoveToBreakEven& MoveToBreakEven;
	s_MoveToBreakEven& MoveToBreakEven_2;

	// End of references

	static const int32_t NUM_ATTACHED_ORDERS = 8;
	static const int32_t ALL_OCO_GROUPS = NUM_ATTACHED_ORDERS;

	struct s_AttachedOrders
	{
		// Zero-based. Do not change this! OCO group is determined based on AttachedOrders[] array index where AttachedOrders[0] is OCO group 1.
		int OCOGroup = 0;

		int AttachedOrderTargetType = SCT_ORDERTYPE_LIMIT;
		double TargetOffset = 0.0;
		double TargetPrice = 0.0;//This depend upon the parent order price or the current price in the case of a market order
		uint64_t TargetInternalOrderID = 0;
		int AttachedOrderStopType = SCT_ORDERTYPE_STOP;
		double StopOffset = 0.0;
		double StopPrice = 0.0;
		uint64_t StopInternalOrderID = 0;
		double AttachedOrderStop_TriggeredTrailStopTriggerPriceOffset = 0.0;
		double AttachedOrderStop_TriggeredTrailStopTrailPriceOffset = 0.0;
		double TrailStopStepPriceAmount = 0.0;
		double TriggeredTrailStopTriggerPriceOffset = 0.0;
		double TriggeredTrailStopTrailPriceOffset = 0.0;
		double QuantityTriggeredAttachedStop_QuantityForTrigger = 0.0;
		double TriggeredLimitOrStopAttachedOrderTriggerOffset = 0.0;//As a price offset
		double OCOGroupQuantity = 0;

		double AttachedOrderMaximumChase = 0.0;

		s_MoveToBreakEven MoveToBreakEven;
		s_MoveToBreakEven MoveToBreakEven_2;

		// Attached Orders for OCO orders (2 orders). These are for the second order in the OCO group:
		double TargetOffset_2 = 0.0;
		double TargetPrice_2 = 0.0;
		uint64_t TargetInternalOrderID_2 = 0;
		double StopOffset_2 = 0.0;
		double StopPrice_2 = 0.0;
		uint64_t StopInternalOrderID_2 = 0;

		uint8_t Reserve[128] = {};

		bool IsTargetSet() const
		{
			return TargetOffset != 0.0 || TargetPrice != 0.0;
		}
		
		bool IsStopSet() const
		{
			return StopOffset != 0.0 || StopPrice != 0.0;
		}

		bool IsSet() const
		{
			return IsTargetSet() || IsStopSet()
				|| TargetOffset_2 != 0.0
				|| TargetPrice_2 != 0.0
				|| StopOffset_2 != 0.0
				|| StopPrice_2 != 0.0;
		}
	}
	AttachedOrders[NUM_ATTACHED_ORDERS + 1];// Adding +1 for 'All OCO Groups'

	s_ACSNewOrder()
		: AttachedOrderTarget1Type(AttachedOrders[0].AttachedOrderTargetType)
		, AttachedOrderTarget2Type(AttachedOrders[1].AttachedOrderTargetType)
		, AttachedOrderTarget3Type(AttachedOrders[2].AttachedOrderTargetType)
		, AttachedOrderTarget4Type(AttachedOrders[3].AttachedOrderTargetType)
		, AttachedOrderTarget5Type(AttachedOrders[4].AttachedOrderTargetType)
		, Target1Offset(AttachedOrders[0].TargetOffset)
		, Target2Offset(AttachedOrders[1].TargetOffset)
		, Target3Offset(AttachedOrders[2].TargetOffset)
		, Target4Offset(AttachedOrders[3].TargetOffset)
		, Target5Offset(AttachedOrders[4].TargetOffset)
		, Target1Price(AttachedOrders[0].TargetPrice)
		, Target2Price(AttachedOrders[1].TargetPrice)
		, Target3Price(AttachedOrders[2].TargetPrice)
		, Target4Price(AttachedOrders[3].TargetPrice)
		, Target5Price(AttachedOrders[4].TargetPrice)
		, Target1InternalOrderID(AttachedOrders[0].TargetInternalOrderID)
		, Target2InternalOrderID(AttachedOrders[1].TargetInternalOrderID)
		, Target3InternalOrderID(AttachedOrders[2].TargetInternalOrderID)
		, Target4InternalOrderID(AttachedOrders[3].TargetInternalOrderID)
		, Target5InternalOrderID(AttachedOrders[4].TargetInternalOrderID)
		, AttachedOrderStop1Type(AttachedOrders[0].AttachedOrderStopType)
		, AttachedOrderStop2Type(AttachedOrders[1].AttachedOrderStopType)
		, AttachedOrderStop3Type(AttachedOrders[2].AttachedOrderStopType)
		, AttachedOrderStop4Type(AttachedOrders[3].AttachedOrderStopType)
		, AttachedOrderStop5Type(AttachedOrders[4].AttachedOrderStopType)
		, Stop1Offset(AttachedOrders[0].StopOffset)
		, Stop2Offset(AttachedOrders[1].StopOffset)
		, Stop3Offset(AttachedOrders[2].StopOffset)
		, Stop4Offset(AttachedOrders[3].StopOffset)
		, Stop5Offset(AttachedOrders[4].StopOffset)
		, Stop1Price(AttachedOrders[0].StopPrice)
		, Stop2Price(AttachedOrders[1].StopPrice)
		, Stop3Price(AttachedOrders[2].StopPrice)
		, Stop4Price(AttachedOrders[3].StopPrice)
		, Stop5Price(AttachedOrders[4].StopPrice)
		, Stop1InternalOrderID(AttachedOrders[0].StopInternalOrderID)
		, Stop2InternalOrderID(AttachedOrders[1].StopInternalOrderID)
		, Stop3InternalOrderID(AttachedOrders[2].StopInternalOrderID)
		, Stop4InternalOrderID(AttachedOrders[3].StopInternalOrderID)
		, Stop5InternalOrderID(AttachedOrders[4].StopInternalOrderID)

		, AttachedOrderStop1_TriggeredTrailStopTriggerPriceOffset(AttachedOrders[0].AttachedOrderStop_TriggeredTrailStopTriggerPriceOffset)
		, AttachedOrderStop2_TriggeredTrailStopTriggerPriceOffset(AttachedOrders[1].AttachedOrderStop_TriggeredTrailStopTriggerPriceOffset)
		, AttachedOrderStop3_TriggeredTrailStopTriggerPriceOffset(AttachedOrders[2].AttachedOrderStop_TriggeredTrailStopTriggerPriceOffset)
		, AttachedOrderStop4_TriggeredTrailStopTriggerPriceOffset(AttachedOrders[3].AttachedOrderStop_TriggeredTrailStopTriggerPriceOffset)
		, AttachedOrderStop5_TriggeredTrailStopTriggerPriceOffset(AttachedOrders[4].AttachedOrderStop_TriggeredTrailStopTriggerPriceOffset)

		, AttachedOrderStop1_TriggeredTrailStopTrailPriceOffset(AttachedOrders[0].AttachedOrderStop_TriggeredTrailStopTrailPriceOffset)
		, AttachedOrderStop2_TriggeredTrailStopTrailPriceOffset(AttachedOrders[1].AttachedOrderStop_TriggeredTrailStopTrailPriceOffset)
		, AttachedOrderStop3_TriggeredTrailStopTrailPriceOffset(AttachedOrders[2].AttachedOrderStop_TriggeredTrailStopTrailPriceOffset)
		, AttachedOrderStop4_TriggeredTrailStopTrailPriceOffset(AttachedOrders[3].AttachedOrderStop_TriggeredTrailStopTrailPriceOffset)
		, AttachedOrderStop5_TriggeredTrailStopTrailPriceOffset(AttachedOrders[4].AttachedOrderStop_TriggeredTrailStopTrailPriceOffset)

		, TrailStopStepPriceAmount(AttachedOrders[0].TrailStopStepPriceAmount)

		, TriggeredTrailStopTriggerPriceOffset(AttachedOrders[0].TriggeredTrailStopTriggerPriceOffset)

		, TriggeredTrailStopTrailPriceOffset(AttachedOrders[0].TriggeredTrailStopTrailPriceOffset)

		, QuantityTriggeredAttachedStop_QuantityForTrigger(AttachedOrders[0].QuantityTriggeredAttachedStop_QuantityForTrigger)

		, TriggeredLimitOrStopAttachedOrderTriggerOffset(AttachedOrders[0].TriggeredLimitOrStopAttachedOrderTriggerOffset)

		, OCOGroup1Quantity(AttachedOrders[0].OCOGroupQuantity)
		, OCOGroup2Quantity(AttachedOrders[1].OCOGroupQuantity)
		, OCOGroup3Quantity(AttachedOrders[2].OCOGroupQuantity)
		, OCOGroup4Quantity(AttachedOrders[3].OCOGroupQuantity)
		, OCOGroup5Quantity(AttachedOrders[4].OCOGroupQuantity)

		, Target1Offset_2(AttachedOrders[0].TargetOffset_2)
		, Target2Offset_2(AttachedOrders[1].TargetOffset_2)
		, Target3Offset_2(AttachedOrders[2].TargetOffset_2)
		, Target4Offset_2(AttachedOrders[3].TargetOffset_2)
		, Target5Offset_2(AttachedOrders[4].TargetOffset_2)

		, Target1Price_2(AttachedOrders[0].TargetPrice_2)
		, Target2Price_2(AttachedOrders[1].TargetPrice_2)
		, Target3Price_2(AttachedOrders[2].TargetPrice_2)
		, Target4Price_2(AttachedOrders[3].TargetPrice_2)
		, Target5Price_2(AttachedOrders[4].TargetPrice_2)

		, Target1InternalOrderID_2(AttachedOrders[0].TargetInternalOrderID_2)
		, Target2InternalOrderID_2(AttachedOrders[1].TargetInternalOrderID_2)
		, Target3InternalOrderID_2(AttachedOrders[2].TargetInternalOrderID_2)
		, Target4InternalOrderID_2(AttachedOrders[3].TargetInternalOrderID_2)
		, Target5InternalOrderID_2(AttachedOrders[4].TargetInternalOrderID_2)

		, Stop1Offset_2(AttachedOrders[0].StopOffset_2)
		, Stop2Offset_2(AttachedOrders[1].StopOffset_2)
		, Stop3Offset_2(AttachedOrders[2].StopOffset_2)
		, Stop4Offset_2(AttachedOrders[3].StopOffset_2)
		, Stop5Offset_2(AttachedOrders[4].StopOffset_2)

		, Stop1Price_2(AttachedOrders[0].StopPrice_2)
		, Stop2Price_2(AttachedOrders[1].StopPrice_2)
		, Stop3Price_2(AttachedOrders[2].StopPrice_2)
		, Stop4Price_2(AttachedOrders[3].StopPrice_2)
		, Stop5Price_2(AttachedOrders[4].StopPrice_2)

		, Stop1InternalOrderID_2(AttachedOrders[0].StopInternalOrderID_2)
		, Stop2InternalOrderID_2(AttachedOrders[1].StopInternalOrderID_2)
		, Stop3InternalOrderID_2(AttachedOrders[2].StopInternalOrderID_2)
		, Stop4InternalOrderID_2(AttachedOrders[3].StopInternalOrderID_2)
		, Stop5InternalOrderID_2(AttachedOrders[4].StopInternalOrderID_2)

		, AttachedOrderStopAllType(AttachedOrders[ALL_OCO_GROUPS].AttachedOrderStopType)
		, StopAllOffset(AttachedOrders[ALL_OCO_GROUPS].StopOffset)
		, StopAllPrice(AttachedOrders[ALL_OCO_GROUPS].StopPrice)
		, StopAllInternalOrderID(AttachedOrders[ALL_OCO_GROUPS].StopInternalOrderID)
		, StopAllOffset_2(AttachedOrders[ALL_OCO_GROUPS].StopOffset_2)
		, StopAllPrice_2(AttachedOrders[ALL_OCO_GROUPS].StopPrice_2)
		, StopAllInternalOrderID_2(AttachedOrders[ALL_OCO_GROUPS].StopInternalOrderID_2)
		, AttachedOrderMaximumChase(AttachedOrders[0].AttachedOrderMaximumChase)
		, MoveToBreakEven(AttachedOrders[0].MoveToBreakEven)
		, MoveToBreakEven_2(AttachedOrders[0].MoveToBreakEven_2)
	{
		for (int ArrayIndex = 0; ArrayIndex < NUM_ATTACHED_ORDERS; ++ArrayIndex)
			AttachedOrders[ArrayIndex].OCOGroup = ArrayIndex;

		AttachedOrders[ALL_OCO_GROUPS].OCOGroup = ALL_OCO_GROUPS;
	}

	void Reset()
	{
		Symbol.Clear();
		TradeAccount.Clear();
		OrderType = SCT_ORDERTYPE_MARKET;

		OrderQuantity = 0;

		Price1 = DBL_MAX;
		Price2 = DBL_MAX;

		InternalOrderID = 0;
		InternalOrderID2 = 0;

		TextTag.Clear();
		TimeInForce = SCT_TIF_UNSET;

		MaximumChaseAsPrice = 0.0;

		StopLimitOrderLimitOffset = DBL_MAX;
		StopLimitOrderLimitOffsetForAttachedOrders = DBL_MAX;

		SubmitAsHeldOrder = 0;

		for (s_AttachedOrders& r_AttachedOrders : AttachedOrders)
		{
			r_AttachedOrders = s_AttachedOrders();
		}
	}

	uint8_t IsPrice1Set() const
	{
		return (Price1 != DBL_MAX);
	}

	uint8_t IsPrice2Set() const
	{
		return (Price2 != DBL_MAX);
	}

	uint8_t AreAttachedOrderVariablesSet() const
	{
		return AttachedOrders[0].TargetOffset != 0.0
			|| AttachedOrders[0].StopOffset != 0.0
			|| AttachedOrders[0].TargetPrice != 0.0
			|| AttachedOrders[0].StopPrice != 0.0
			|| AttachedOrders[ALL_OCO_GROUPS].StopOffset != 0.0
			|| AttachedOrders[ALL_OCO_GROUPS].TargetOffset != 0.0
			|| AttachedOrders[ALL_OCO_GROUPS].StopPrice != 0.0
			|| AttachedOrders[ALL_OCO_GROUPS].TargetPrice != 0.0
			;
	}
	
	uint8_t AreFirstOCOGroupOCOOrder2AttachedOrderVariablesSet() const
	{
		return AttachedOrders[0].TargetOffset_2 != 0.0
				|| AttachedOrders[0].StopOffset_2 != 0.0
				|| AttachedOrders[0].TargetPrice_2 != 0.0
				|| AttachedOrders[0].StopPrice_2 != 0.0
				;
	}

};

typedef s_ACSNewOrder s_SCNewOrder;

/*==========================================================================*/

struct s_ACSTradeOrder// Reviewed
{
	static const int CURRENT_VERSION = 19;
	const int Version = CURRENT_VERSION;

	t_InternalOrderIDType InternalOrderID = 0;
	SCString Symbol;
	SCString TradeAccount;
	int IsSimulated = 0;
	int SourceChartNumber = 0;
	SCString SourceChartbookFileName;

	int OrderTypeAsInt = 0;
	SCString OrderType;
	SCString TextTag;

	double OrderQuantity = 0;
	double Price1 = 0.0;
	double Price2 = 0.0;
	double AvgFillPrice = 0.0;

	SCOrderStatusCodeEnum OrderStatusCode = SCT_OSC_UNSPECIFIED;

	double FilledQuantity = 0;

	t_InternalOrderIDType ParentInternalOrderID = 0;
	t_InternalOrderIDType LinkID = 0;

	SCDateTime LastActivityTime;

	OpenCloseEnum OpenClose = OCE_UNDEFINED;
	BuySellEnum BuySell = BSE_UNDEFINED;

	SCDateTime EntryDateTime;

	double LastModifyQuantity = 0;
	double LastModifyPrice1 = 0.0;

	double LastFillPrice = 0.0;
	double LastFillQuantity = 0;

	t_InternalOrderIDType TargetChildInternalOrderID = 0;
	t_InternalOrderIDType StopChildInternalOrderID = 0;
	t_InternalOrderIDType OCOSiblingInternalOrderID = 0;

	t_Int32QuantityType EstimatedPositionInQueue = 0;

	int TriggeredTrailingStopTriggerHit = 0;

	SCString LastOrderActionSource;

	uint64_t TrueExchangeOrderID = 0;

	SCTimeInForceEnum TimeInForce = SCT_TIF_UNSET;

	int MoveToBreakEven1Type = MOVETO_BE_ACTION_TYPE_NONE;
	int MoveToBreakEven2Type = MOVETO_BE_ACTION_TYPE_NONE;


	s_ACSTradeOrder()
	{
	}

	uint8_t IsWorking()
	{
		return IsWorkingOrderStatus(OrderStatusCode);
	}

	uint8_t IsLimitOrder()
	{
		return (OrderTypeAsInt ==  SCT_ORDERTYPE_LIMIT
			|| OrderTypeAsInt == SCT_ORDERTYPE_MARKET_IF_TOUCHED
			|| OrderTypeAsInt == SCT_ORDERTYPE_LIMIT_CHASE
			|| OrderTypeAsInt == SCT_ORDERTYPE_LIMIT_TOUCH_CHASE);
	}

	uint8_t IsAttachedOrder()
	{
		return ParentInternalOrderID != 0;
	}
};

typedef s_ACSTradeOrder s_SCTradeOrder;

/*==========================================================================*/
struct s_ACSPositionData// Reviewed
{
	static const int CURRENT_POSITION_DATA_VERSION = 12;

	const int Version = CURRENT_POSITION_DATA_VERSION;

	SCString Symbol;
	double PositionQuantity = 0;
	double AveragePrice = 0;
	double OpenProfitLoss = 0;
	double CumulativeProfitLoss = 0;
	int WinTrades = 0;
	int LoseTrades = 0;
	int TotalTrades = 0;
	double MaximumOpenPositionLoss = 0;
	double MaximumOpenPositionProfit = 0;
	double LastTradeProfitLoss = 0;

	double PositionQuantityWithAllWorkingOrders = 0;
	double PositionQuantityWithExitWorkingOrders = 0;
	int WorkingOrdersExist = 0;

	double DailyProfitLoss = 0;

	SCDateTime LastFillDateTime;
	SCDateTime LastEntryDateTime;
	SCDateTime LastExitDateTime;

	double PriceHighDuringPosition = 0;
	double DailyTotalQuantityFilled = 0;
	double PriceLowDuringPosition = 0;
	double PriorPositionQuantity = 0;
	double PositionQuantityWithExitMarketOrders = 0;

	double TotalQuantityFilled = 0;

	double LastTradeQuantity = 0;

	double TradeStatsDailyProfitLoss = 0;
	double TradeStatsDailyClosedQuantity = 0;
	double TradeStatsOpenProfitLoss = 0;
	double TradeStatsOpenQuantity = 0;

	int NonAttachedWorkingOrdersExist = 0;

	SCString TradeAccount;

	double PositionQuantityWithMarketWorkingOrders = 0;
	double PositionQuantityWithAllWorkingOrdersExceptNonMarketExits = 0;
	double PositionQuantityWithAllWorkingOrdersExceptAllExits = 0;
	double AllWorkingBuyOrdersQuantity = 0;
	double AllWorkingSellOrdersQuantity = 0;

	s_ACSPositionData()
	{
	}

};

typedef s_ACSPositionData s_SCPositionData;

/*==========================================================================*/

struct s_GetOHLCOfTimePeriod// Reviewed
{
	s_GetOHLCOfTimePeriod(SCDateTime StartDateTime, SCDateTime EndDateTime, t_ChartArrayDataType& Open, t_ChartArrayDataType& High, t_ChartArrayDataType& Low, t_ChartArrayDataType& Close, t_ChartArrayDataType& NextOpen, int& NumberOfBars, SCDateTime& TotalTimeSpan)
	:	m_Open(Open),
		m_High(High),
		m_Low(Low),
		m_Close(Close),
		m_NextOpen(NextOpen),
		m_NumberOfBars(NumberOfBars),
		m_TotalTimeSpan(TotalTimeSpan)
	{
		m_StartDateTime = StartDateTime;
		m_EndDateTime = EndDateTime;
	}

	SCDateTime m_StartDateTime;
	SCDateTime m_EndDateTime;
	t_ChartArrayDataType& m_Open;
	t_ChartArrayDataType& m_High;
	t_ChartArrayDataType& m_Low;
	t_ChartArrayDataType& m_Close;
	t_ChartArrayDataType& m_NextOpen;
	int& m_NumberOfBars;
	SCDateTime& m_TotalTimeSpan;
};

/*==========================================================================*/

typedef void (SCDLLCALL* fp_SCDLLOnArrayUsed)(int);

template <typename T> class c_ArrayWrapper;
template <typename T> class c_ConstArrayWrapper;

template <typename T>
class c_ArrayWrapper //Reviewed
{
	private:
		T* m_Data;
		int m_NumElements;

		fp_SCDLLOnArrayUsed m_fp_OnArrayUsed;
		int m_OnArrayUsedParam;

		int m_NumExtendedElements;
		int m_TotalNumElements;

		T m_DefaultElement;

	public:
		c_ArrayWrapper()
		{
			ResetMembers();
		}

		explicit c_ArrayWrapper(int Unused)
		{
			ResetMembers();
		}

		c_ArrayWrapper(const c_ArrayWrapper& Src)
			: m_Data(Src.m_Data)
			, m_NumElements(Src.m_NumElements)
			, m_NumExtendedElements(Src.m_NumExtendedElements)
			, m_TotalNumElements(Src.m_TotalNumElements)
			, m_fp_OnArrayUsed(Src.m_fp_OnArrayUsed)
			, m_OnArrayUsedParam(Src.m_OnArrayUsedParam)
			, m_DefaultElement(0)
		{
			
		}

		const c_ArrayWrapper& operator = (const c_ArrayWrapper& Src)
		{
			m_Data = Src.m_Data;
			m_NumElements = Src.m_NumElements;
			m_NumExtendedElements = Src.m_NumExtendedElements;
			m_TotalNumElements = Src.m_TotalNumElements;
			m_fp_OnArrayUsed = Src.m_fp_OnArrayUsed;
			m_OnArrayUsedParam = Src.m_OnArrayUsedParam;
			m_DefaultElement = Src.m_DefaultElement;

			return *this;
		}

		void ResetMembers()
		{
			m_Data = nullptr;
			m_NumElements = 0;
			m_NumExtendedElements = 0;
			m_TotalNumElements = 0;
			m_fp_OnArrayUsed = nullptr;
			m_OnArrayUsedParam = 0;
			m_DefaultElement = T(0);

		}

		void AllocateArray()
		{
			if (m_Data == nullptr)
			{
				if (m_fp_OnArrayUsed != nullptr)
				{
					// This will allocate and set up the array if it can
					m_fp_OnArrayUsed(m_OnArrayUsedParam);
				}
			}
		}

		T& operator [] (int Index)
		{
			return ElementAt(Index);
		}

		const T& operator [] (int Index) const
		{
			return ElementAt(Index);
		}

		T& ElementAt(int Index)
		{
			if (m_Data == nullptr)
			{
				if (m_fp_OnArrayUsed != nullptr)
				{
					// This will allocate and set up the array if it can
					m_fp_OnArrayUsed(m_OnArrayUsedParam);
				}

				if (m_Data == nullptr)
					return m_DefaultElement;
			}

			if (m_TotalNumElements == 0)
				return m_DefaultElement;

			if (Index < 0)
				Index = 0;

			if (Index >= m_TotalNumElements)
				Index = m_TotalNumElements - 1;

			return m_Data[Index];
		}

		const T& ElementAt(int Index) const
		{
			if (m_Data == nullptr)
			{
				if (m_fp_OnArrayUsed != nullptr)
				{
					// This will allocate and set up the array if it can
					m_fp_OnArrayUsed(m_OnArrayUsedParam);
				}

				if (m_Data == nullptr)
					return m_DefaultElement;
			}

			if (m_TotalNumElements == 0)
				return m_DefaultElement;

			if (Index < 0)
				Index = 0;

			if (Index >= m_TotalNumElements)
				Index = m_TotalNumElements - 1;

			return m_Data[Index];
		}

		T& GetAt(int Index)
		{
			return m_Data[Index];
		}

		const T& GetAt(int Index) const
		{
			return m_Data[Index];
		}

		// For Sierra Chart internal use only.
		void InternalSetArray(T* DataPointer, int Size, int NumExtendedElements = 0)
		{
			m_NumElements = Size;
			m_NumExtendedElements = NumExtendedElements;

			if (m_NumElements == 0)
				m_TotalNumElements = 0;
			else
				m_TotalNumElements = m_NumElements + m_NumExtendedElements;

			m_Data = DataPointer;
		}

		// For Sierra Chart internal use only
		void InternalSetOnUsed(fp_SCDLLOnArrayUsed OnArrayUsed, int Param)
		{
			m_fp_OnArrayUsed = OnArrayUsed;
			m_OnArrayUsedParam = Param;
		}

		int GetArraySize() const
		{
			return m_NumElements;
		}

		int GetExtendedArraySize() const
		{
			return m_TotalNumElements;//m_NumElements + m_NumExtendedElements;
		}

		// This should only be used when absolutely necessary and you know what
		// you are doing with it.
		T* GetPointer()
		{
			//Returns non-constant data pointer which can be used for rapidly setting blocks of data
			return m_Data;
		}

		// This should only be used when absolutely necessary and you know what
		// you are doing with it.
		const T* GetPointer() const
		{
			return m_Data;
		}

	friend class c_ConstArrayWrapper<T>;
};

template <typename T>
class c_ConstArrayWrapper//Reviewed
{
	private:
		const T* m_Data;
		int m_NumElements;

		fp_SCDLLOnArrayUsed m_OnArrayUsed;
		int m_OnArrayUsedParam;

		int m_NumExtendedElements;
		int m_TotalNumElements;

		T m_DefaultElement;

	public:
		c_ConstArrayWrapper()
			: m_Data(nullptr)
			, m_NumElements(0)
			, m_NumExtendedElements(0)
			, m_TotalNumElements(0)
			, m_OnArrayUsed(nullptr)
			, m_OnArrayUsedParam(0)
			, m_DefaultElement(0)
		{

		}
		explicit c_ConstArrayWrapper(int i)
			: m_Data(nullptr)
			, m_NumElements(0)
			, m_NumExtendedElements(0)
			, m_TotalNumElements(0)
			, m_OnArrayUsed(nullptr)
			, m_OnArrayUsedParam(0)
			, m_DefaultElement(0)
		{

		}
		c_ConstArrayWrapper(const c_ConstArrayWrapper& Src)
			: m_Data(Src.m_Data)
			, m_NumElements(Src.m_NumElements)
			, m_NumExtendedElements(Src.m_NumExtendedElements)
			, m_TotalNumElements(Src.m_TotalNumElements)
			, m_OnArrayUsed(Src.m_OnArrayUsed)
			, m_OnArrayUsedParam(Src.m_OnArrayUsedParam)
			, m_DefaultElement(0)
		{

		}

		c_ConstArrayWrapper(const c_ArrayWrapper<T>& Src)
			: m_Data(Src.m_Data)
			, m_NumElements(Src.m_NumElements)
			, m_NumExtendedElements(Src.m_NumExtendedElements)
			, m_TotalNumElements(Src.m_TotalNumElements)
			, m_OnArrayUsed(Src.m_OnArrayUsed)
			, m_OnArrayUsedParam(Src.m_OnArrayUsedParam)
			, m_DefaultElement(0)
		{

		}

		~c_ConstArrayWrapper()
		{
		}

		const c_ConstArrayWrapper& operator = (const c_ConstArrayWrapper& Src)
		{
			m_Data = Src.m_Data;
			m_NumElements = Src.m_NumElements;
			m_NumExtendedElements = Src.m_NumExtendedElements;
			m_TotalNumElements = Src.m_TotalNumElements;
			m_OnArrayUsed = Src.m_OnArrayUsed;
			m_OnArrayUsedParam = Src.m_OnArrayUsedParam;
			m_DefaultElement = Src.m_DefaultElement;

			return *this;
		}
		const c_ConstArrayWrapper& operator = (const c_ArrayWrapper<T>& Src)
		{
			m_Data = Src.m_Data;
			m_NumElements = Src.m_NumElements;
			m_NumExtendedElements = Src.m_NumExtendedElements;
			m_TotalNumElements = Src.m_TotalNumElements;
			m_OnArrayUsed = Src.m_OnArrayUsed;
			m_OnArrayUsedParam = Src.m_OnArrayUsedParam;
			m_DefaultElement = Src.m_DefaultElement;

			return *this;
		}

		const T& operator [] (int Index) const
		{
			return ElementAt(Index);
		}

		const T& ElementAt(int Index) const
		{
			if (m_Data == nullptr)
			{
				if (m_OnArrayUsed != nullptr)
					m_OnArrayUsed(m_OnArrayUsedParam);  // This will allocate and set up the array if it can

				if (m_Data == nullptr)
					return m_DefaultElement;
			}

			if (m_TotalNumElements == 0)
				return m_DefaultElement;

			if (Index < 0)
				Index = 0;

			if (Index >= m_TotalNumElements)
				Index = m_TotalNumElements - 1;

			return m_Data[Index];
		}

		// For Sierra Chart internal use only
		void InternalSetArray(const T* DataPointer, int Size, int NumExtendedElements = 0)
		{
			m_NumElements = Size;
			m_NumExtendedElements = NumExtendedElements;

			if (m_NumElements == 0)
				m_TotalNumElements = 0;
			else
				m_TotalNumElements = m_NumElements + m_NumExtendedElements;

			m_Data = DataPointer;
		}

		// For Sierra Chart internal use only
		void InternalSetOnUsed(fp_SCDLLOnArrayUsed OnArrayUsed, int Param)
		{
			m_OnArrayUsed = OnArrayUsed;
			m_OnArrayUsedParam = Param;
		}

		int GetArraySize() const
		{
			return m_NumElements;
		}

		int GetExtendedArraySize() const
		{
			return m_TotalNumElements; //m_NumElements + m_NumExtendedElements;
		}

		// This should only be used when absolutely necessary and you know what
		// you are doing with it.
		const T* GetPointer() const
		{
			return m_Data;
		}

		friend class c_ArrayWrapper<T>;
};

/*==========================================================================*/

class SCDateTimeArray//Reviewed
	: public c_ArrayWrapper<SCDateTime>
{
	public:
		/*====================================================================
			Days since 1899-12-30.
		--------------------------------------------------------------------*/
		int DateAt(int Index) const
		{
			return ElementAt(Index).GetDate();
		}
		/*====================================================================
			Seconds since midnight.
		--------------------------------------------------------------------*/
		int TimeAt(int Index) const
		{
			return ElementAt(Index).GetTimeInSeconds();
		}

		/*====================================================================
			Returns the date that was set.
		--------------------------------------------------------------------*/
		int SetDateAt(int Index, int Date)
		{
			ElementAt(Index) = SCDateTime(Date, TimeAt(Index));
			return Date;
		}
		/*====================================================================
			Returns the time that was set.
		--------------------------------------------------------------------*/
		int SetTimeAt(int Index, int Time)
		{
			ElementAt(Index) = SCDateTime(DateAt(Index), Time);
			return Time;
		}
};

typedef SCDateTimeArray &SCDateTimeArrayRef;
typedef c_ArrayWrapper<uint16_t> SCUShortArray;
typedef c_ArrayWrapper<unsigned int> SCUIntArray;
typedef c_ArrayWrapper<unsigned int>& SCUIntArrayRef;
typedef c_ArrayWrapper<SCUIntArray> SCUIntArrayArray;
typedef c_ArrayWrapper<t_ChartArrayDataType> SCFloatArray;

typedef c_ArrayWrapper<t_ChartArrayDataType> SCChartDataArray;

typedef c_ArrayWrapper<uint32_t> SCColorArray;
typedef c_ArrayWrapper<uint32_t>& SCColorArrayRef;
typedef c_ConstArrayWrapper<uint16_t> SCConstUShortArray;
typedef c_ConstArrayWrapper<char> SCConstCharArray;

typedef c_ArrayWrapper<t_ChartArrayDataType> SCConstFloatArray;

typedef c_ArrayWrapper<SCFloatArray>& SCBaseDataRef;
typedef c_ArrayWrapper<t_ChartArrayDataType>& SCFloatArrayRef;
typedef c_ArrayWrapper<t_ChartArrayDataType>& SCConstFloatArrayRef;
typedef const c_ArrayWrapper<t_ChartArrayDataType>& SCFloatArrayInRef;

typedef c_ArrayWrapper<SCConstFloatArray> SCConstFloatArrayArray;
typedef c_ArrayWrapper<SCFloatArray> SCFloatArrayArray;

typedef c_ArrayWrapper<SCString> SCStringArray;

class SCGraphData //Reviewed
	: public SCFloatArrayArray
{
	private:
		SCFloatArray BaseData[ACSIL_MAXIMUM_STUDY_SUBGRAPHS];

	public:
		SCGraphData()
		{
			InternalSetArray(BaseData, ACSIL_MAXIMUM_STUDY_SUBGRAPHS);
		}

		SCFloatArrayRef InternalAccessBaseDataArray(int Index)
		{
			if (Index < 0)
				return BaseData[0];

			if (Index >= ACSIL_MAXIMUM_STUDY_SUBGRAPHS)
				return BaseData[ACSIL_MAXIMUM_STUDY_SUBGRAPHS - 1];

			return BaseData[Index];
		}
};

/*==========================================================================*/
struct s_SCSubgraph_260 //Reviewed
{
	SCString Name;

	uint32_t PrimaryColor = 0;
	uint32_t SecondaryColor = 0;
	uint32_t SecondaryColorUsed = 0;  // boolean

	uint16_t DrawStyle = 0;
	SubgraphLineStyles LineStyle = LINESTYLE_SOLID;
	uint16_t LineWidth = 0;
	uint8_t UseLabelsColor = 0;  // Line label Name/Value
	uint8_t DisplayNameValueInDataLine = 0;

	SCFloatArray Data;  // Array of data values
	SCColorArray DataColor;  // Array of colors for each of the data elements

	SCFloatArrayArray Arrays;  // Array of extra arrays

	uint8_t IncludeInStudySummary = 0;  // bool
	uint8_t UseStudySummaryCellBackgroundColor = 0;  // bool
	uint8_t AutoColoring = 0;  // bool

	int GraphicalDisplacement = 0;

	int DrawZeros = 0;  // bool

	// This controls whether the Subgraph name and value are displayed in the Values windows and on the Region Data Line.
	uint16_t DisplayNameValueInWindowsFlags = 0;

	uint32_t LineLabel = 0;  // Line label Name/Value
	int ExtendedArrayElementsToGraph = 0;

	SCString TextDrawStyleText;

	t_ChartArrayDataType GradientAngleUnit = 0;
	t_ChartArrayDataType GradientAngleMax = 0;

	SCString ShortName;
	uint32_t StudySummaryCellBackgroundColor = 0;
	SCString StudySummaryCellText;
	uint32_t LabelsColor = 0;
	uint8_t IncludeInSpreadsheet = 0;
	uint8_t UseTransparentLabelBackground = 0;
	int16_t ValueFormat = -1;// -1 = Unset

	uint8_t Reserve[38] = {};

	s_SCSubgraph_260()
	{
	}

	// This constructor is so this struct can work as an c_ArrayWrapper element
	explicit s_SCSubgraph_260(int Integer)
	{
	
	}

	t_ChartArrayDataType& operator [] (int Index)
	{
		return Data[Index];
	}

	operator SCFloatArray& ()
	{
		return Data;
	}
};

typedef c_ArrayWrapper<s_SCSubgraph_260> SCSubgraph260Array;
typedef s_SCSubgraph_260& SCSubgraph260Ref;
typedef s_SCSubgraph_260& SCSubgraphRef;

/*==========================================================================*/
struct s_ChartStudySubgraphValues //Reviewed 
{
	int ChartNumber = 0;
	int StudyID = 0;
	int SubgraphIndex = 0;
};

struct s_SCInput_145 //Reviewed 
{
	SCString Name;

	unsigned char ValueType = 0;
	unsigned char Reserved1 = 0;
	uint16_t DisplayOrder = 0;
	#pragma pack(push, 4)  // This is necessary otherwise data items larger that 4 bytes will throw off the alignment and size of the union
	union
	{
		unsigned int IndexValue;
		float FloatValue; //Do not change to double
		unsigned int BooleanValue;
		struct
		{ 
			union
			{
				double DateTimeValue;  // SCDateTime
				int64_t DateTimeValueAsInt;  // SCDateTime
			};

			unsigned int TimeZoneValue;
		};

		int IntValue;
		unsigned int ColorValue;
		s_ChartStudySubgraphValues ChartStudySubgraphValues;
		double DoubleValue;
		struct
		{
			uint8_t StringModified;
			const char* StringValue;
		};

		unsigned char ValueBytes[16] = {};
	};

	union
	{
		float FloatValueMin;
		double DateTimeValueMin;  // SCDateTime
		int64_t DateTimeValueMinAsInt; // SCDateTime
		int IntValueMin;
		double DoubleValueMin;

		unsigned char ValueBytesMin[16] = {};
	};

	union
	{
		float FloatValueMax;
		double DateTimeValueMax;  // SCDateTime
		int64_t DateTimeValueMaxAsInt; // SCDateTime
		int IntValueMax;
		double DoubleValueMax;

		unsigned char ValueBytesMax[16] = {};
	};
	#pragma pack(pop)

	// Do not use or modify these.  For internal use only
	int InputIndex = 0;

	void (SCDLLCALL* InternalSetCustomStrings)(int InputIndex, const char* CustomStrings) = nullptr;
	const char* SelectedCustomInputString = nullptr;

	void (SCDLLCALL* InternalSetDescription)(int InputIndex, const char* Description) = nullptr;

	char Reserve[48] = {};

	s_SCInput_145()
	{
	}

	explicit s_SCInput_145(int Integer)
	{
	}

	void Clear()
	{
		*this = s_SCInput_145();
	}

	uint8_t UsesStringValue() const
	{
		return ValueType == STRING_VALUE
			|| ValueType == PATH_AND_FILE_NAME_VALUE
			|| ValueType == FIND_SYMBOL_VALUE;
	}

	unsigned int GetIndex() const
	{
		switch (ValueType)
		{
			case OHLC_VALUE:  // IndexValue
			case STUDYINDEX_VALUE:  // IndexValue
			case SUBGRAPHINDEX_VALUE:  // IndexValue
			case MOVAVGTYPE_VALUE:  // IndexValue
			case TIME_PERIOD_LENGTH_UNIT_VALUE:
			case STUDYID_VALUE:  // IndexValue
			case CANDLESTICK_PATTERNS_VALUE:
			case CUSTOM_STRING_VALUE:
			case TIMEZONE_VALUE:  // IndexValue
			case ALERT_SOUND_NUMBER_VALUE:
			return IndexValue;

			case FLOAT_VALUE:  // FloatValue
			return static_cast<unsigned int>((FloatValue < 0.0f) ? (FloatValue - 0.5f) : (FloatValue + 0.5f));

			case YESNO_VALUE:  // BooleanValue
			return (BooleanValue != 0) ? 1 : 0;

			case DATE_VALUE:  // DateTimeValue
			case TIME_VALUE:  // DateTimeValue
			case DATETIME_VALUE:  // DateTimeValue
			return 0;

			case INT_VALUE:  // IntValue
			case CHART_NUMBER:
			return static_cast<unsigned int>(IntValue);

			case COLOR_VALUE:  // ColorValue
			return static_cast<unsigned int>(ColorValue);

			case CHART_STUDY_SUBGRAPH_VALUES:
			case STUDY_SUBGRAPH_VALUES:
			case CHART_STUDY_VALUES:
			return 0;

			case DOUBLE_VALUE:  // DoubleValue
			return static_cast<unsigned int>((DoubleValue < 0.0) ? (DoubleValue - 0.5f) : (DoubleValue + 0.5f));

			case TIME_WITH_TIMEZONE_VALUE:
			return TimeZoneValue;

			case STRING_VALUE:
			case PATH_AND_FILE_NAME_VALUE:
			case FIND_SYMBOL_VALUE:
			return 0;

			case DATE_VALUE_AS_INT: // DateTimeValueAsInt
			case TIME_VALUE_AS_INT: // DateTimeValueAsInt
			case DATETIME_VALUE_AS_INT: // DateTimeValueAsInt
			return 0;

			case TIME_WITH_TIMEZONE_VALUE_AS_INT:
			return TimeZoneValue;

			default:
			case NO_VALUE:
			return 0;
		}
	}

	float GetFloat() const
	{
		switch (ValueType)
		{
			case OHLC_VALUE:  // IndexValue
			case STUDYINDEX_VALUE:  // IndexValue
			case SUBGRAPHINDEX_VALUE:  // IndexValue
			case MOVAVGTYPE_VALUE:  // IndexValue
			case TIME_PERIOD_LENGTH_UNIT_VALUE:
			case STUDYID_VALUE:  // IndexValue
			case CANDLESTICK_PATTERNS_VALUE:
			case CUSTOM_STRING_VALUE:
			case TIMEZONE_VALUE:  // IndexValue
			case ALERT_SOUND_NUMBER_VALUE:
			return static_cast<float>(IndexValue);

			case FLOAT_VALUE:  // FloatValue
			return FloatValue;

			case YESNO_VALUE:  // BooleanValue
			return (BooleanValue != 0) ? 1.0f : 0.0f;

			case DATE_VALUE:  // DateTimeValue
			case TIME_VALUE:  // DateTimeValue
			case DATETIME_VALUE:  // DateTimeValue
			return 0.0f;

			case INT_VALUE:  // IntValue
			case CHART_NUMBER:
			return static_cast<float>(IntValue);

			case COLOR_VALUE:  // ColorValue
			return 0.0f;

			case CHART_STUDY_SUBGRAPH_VALUES:
			case STUDY_SUBGRAPH_VALUES:
			case CHART_STUDY_VALUES:
			return 0.0f;

			case DOUBLE_VALUE:  // DoubleValue
			return static_cast<float>(DoubleValue);

			case TIME_WITH_TIMEZONE_VALUE:
			return 0.0f;

			case STRING_VALUE:
			case PATH_AND_FILE_NAME_VALUE:
			case FIND_SYMBOL_VALUE:
			return 0.0f;

			case DATE_VALUE_AS_INT: // DateTimeValueAsInt
			case TIME_VALUE_AS_INT: // DateTimeValueAsInt
			case DATETIME_VALUE_AS_INT: // DateTimeValueAsInt
			return 0.0f;

			case TIME_WITH_TIMEZONE_VALUE_AS_INT:
			return 0.0f;

			default:
			case NO_VALUE:
			return 0.0f;
		}
	}

	unsigned int GetBoolean() const
	{
		switch (ValueType)
		{
			case OHLC_VALUE:  // IndexValue
			case STUDYINDEX_VALUE:  // IndexValue
			case SUBGRAPHINDEX_VALUE:  // IndexValue
			case MOVAVGTYPE_VALUE:  // IndexValue
			case TIME_PERIOD_LENGTH_UNIT_VALUE:
			case STUDYID_VALUE:  // IndexValue
			case CANDLESTICK_PATTERNS_VALUE:
			case CUSTOM_STRING_VALUE:
			case TIMEZONE_VALUE:  // IndexValue
			case ALERT_SOUND_NUMBER_VALUE:
			return (IndexValue != 0) ? 1 : 0;

			case FLOAT_VALUE:  // FloatValue
			return (FloatValue != 0.0f) ? 1 : 0;

			case YESNO_VALUE:  // BooleanValue
			return (BooleanValue != 0) ? 1 : 0;

			case DATE_VALUE:  // DateTimeValue
			case TIME_VALUE:  // DateTimeValue
			case DATETIME_VALUE:  // DateTimeValue
			return (DateTimeValue != 0) ? 1 : 0;

			case INT_VALUE:  // IntValue
			case CHART_NUMBER:
			return (IntValue != 0) ? 1 : 0;

			case COLOR_VALUE:  // ColorValue
			return (ColorValue != 0) ? 1 : 0;

			case CHART_STUDY_SUBGRAPH_VALUES:
			case STUDY_SUBGRAPH_VALUES:
			case CHART_STUDY_VALUES:
			return 0;

			case DOUBLE_VALUE:  // DoubleValue
			return (DoubleValue != 0.0) ? 1 : 0;

			case TIME_WITH_TIMEZONE_VALUE:
			return (DateTimeValue != 0) ? 1 : 0;

			case STRING_VALUE:
			case PATH_AND_FILE_NAME_VALUE:
			case FIND_SYMBOL_VALUE:
			return 0;

			case DATE_VALUE_AS_INT: // DateTimeValueAsInt
			case TIME_VALUE_AS_INT: // DateTimeValueAsInt
			case DATETIME_VALUE_AS_INT: // DateTimeValueAsInt
			return (DateTimeValueAsInt != 0) ? 1 : 0;

			case TIME_WITH_TIMEZONE_VALUE_AS_INT:
			return (DateTimeValueAsInt != 0) ? 1 : 0;

			default:
			case NO_VALUE:
			return 0;
		}
	}

	SCDateTime GetDateTime() const
	{
		switch (ValueType)
		{
			case OHLC_VALUE:  // IndexValue
			case STUDYINDEX_VALUE:  // IndexValue
			case SUBGRAPHINDEX_VALUE:  // IndexValue
			case MOVAVGTYPE_VALUE:  // IndexValue
			case TIME_PERIOD_LENGTH_UNIT_VALUE:
			case STUDYID_VALUE:  // IndexValue
			case CANDLESTICK_PATTERNS_VALUE:
			case CUSTOM_STRING_VALUE:
			case TIMEZONE_VALUE:  // IndexValue
			case ALERT_SOUND_NUMBER_VALUE:
			return SCDateTime();

			case FLOAT_VALUE:  // FloatValue
			return SCDateTime();

			case YESNO_VALUE:  // BooleanValue
			return SCDateTime();

			case DATE_VALUE:  // DateTimeValue
			case TIME_VALUE:  // DateTimeValue
			case DATETIME_VALUE:  // DateTimeValue
			return SCDateTime::FromDouble(DateTimeValue);

			case INT_VALUE:  // IntValue
			case CHART_NUMBER:
			return SCDateTime();

			case COLOR_VALUE:  // ColorValue
			return SCDateTime();

			case CHART_STUDY_SUBGRAPH_VALUES:
			case STUDY_SUBGRAPH_VALUES:
			case CHART_STUDY_VALUES:
			return SCDateTime();

			case DOUBLE_VALUE:  // DoubleValue
			return SCDateTime();

			case TIME_WITH_TIMEZONE_VALUE:
			return SCDateTime::FromDouble(DateTimeValue);

			case STRING_VALUE:
			case PATH_AND_FILE_NAME_VALUE:
			case FIND_SYMBOL_VALUE:
			return SCDateTime();

			case DATE_VALUE_AS_INT: // DateTimeValueAsInt
			case TIME_VALUE_AS_INT: // DateTimeValueAsInt
			case DATETIME_VALUE_AS_INT: // DateTimeValueAsInt
			return SCDateTime::MICROSECONDS(DateTimeValueAsInt);

			case TIME_WITH_TIMEZONE_VALUE_AS_INT:
			return SCDateTime::MICROSECONDS(DateTimeValueAsInt);

			default:
			case NO_VALUE:
			return SCDateTime();
		}
	}

	int GetInt() const
	{
		switch (ValueType)
		{
			case OHLC_VALUE:  // IndexValue
			case STUDYINDEX_VALUE:  // IndexValue
			case SUBGRAPHINDEX_VALUE:  // IndexValue
			case MOVAVGTYPE_VALUE:  // IndexValue
			case TIME_PERIOD_LENGTH_UNIT_VALUE:
			case STUDYID_VALUE:  // IndexValue
			case CANDLESTICK_PATTERNS_VALUE:
			case CUSTOM_STRING_VALUE:
			case TIMEZONE_VALUE:  // IndexValue
			case ALERT_SOUND_NUMBER_VALUE:
			return static_cast<int>(IndexValue);

			case FLOAT_VALUE:  // FloatValue
			return static_cast<int>((FloatValue < 0.0f) ? (FloatValue - 0.5f) : (FloatValue + 0.5f));

			case YESNO_VALUE:  // BooleanValue
			return (BooleanValue != 0) ? 1 : 0;

			case DATE_VALUE:  // DateTimeValue
			return SCDateTime::FromDouble(DateTimeValue).GetDate();

			case TIME_VALUE:  // DateTimeValue
			return SCDateTime::FromDouble(DateTimeValue).GetTimeInSeconds();

			case DATETIME_VALUE:  // DateTimeValue
			return 0;

			case INT_VALUE:  // IntValue
			case CHART_NUMBER:
			return IntValue;

			case COLOR_VALUE:  // ColorValue
			return static_cast<int>(ColorValue);

			case CHART_STUDY_SUBGRAPH_VALUES:
			case STUDY_SUBGRAPH_VALUES:
			case CHART_STUDY_VALUES:
			return 0;

			case DOUBLE_VALUE:  // DoubleValue
			return static_cast<int>((DoubleValue < 0.0) ? (DoubleValue - 0.5) : (DoubleValue + 0.5));

			case TIME_WITH_TIMEZONE_VALUE:
			return SCDateTime::FromDouble(DateTimeValue).GetTimeInSeconds();

			case STRING_VALUE:
			case PATH_AND_FILE_NAME_VALUE:
			case FIND_SYMBOL_VALUE:
			return 0;

			case DATE_VALUE_AS_INT: // DateTimeValueAsInt
			return SCDateTime::MICROSECONDS(DateTimeValueAsInt).GetDate();

			case TIME_VALUE_AS_INT: // DateTimeValueAsInt
			return SCDateTime::MICROSECONDS(DateTimeValueAsInt).GetTime();

			case DATETIME_VALUE_AS_INT:  // DateTimeValueAsInt
			return 0;

			case TIME_WITH_TIMEZONE_VALUE_AS_INT:
			return SCDateTime::MICROSECONDS(DateTimeValueAsInt).GetTimeInSeconds();

			default:
			case NO_VALUE:
			return 0;
		}
	}

	unsigned int GetColor() const
	{
		switch (ValueType)
		{
			case OHLC_VALUE:  // IndexValue
			case STUDYINDEX_VALUE:  // IndexValue
			case SUBGRAPHINDEX_VALUE:  // IndexValue
			case MOVAVGTYPE_VALUE:  // IndexValue
			case TIME_PERIOD_LENGTH_UNIT_VALUE:
			case STUDYID_VALUE:  // IndexValue
			case CANDLESTICK_PATTERNS_VALUE:
			case CUSTOM_STRING_VALUE:
			case TIMEZONE_VALUE:  // IndexValue
			case ALERT_SOUND_NUMBER_VALUE:
			return static_cast<unsigned int>(IndexValue);

			case FLOAT_VALUE:  // FloatValue
			return 0;

			case YESNO_VALUE:  // BooleanValue
			return (BooleanValue != 0) ? RGB_COLOR(255,255,255) : 0;

			case DATE_VALUE:  // DateTimeValue
			case TIME_VALUE:  // DateTimeValue
			case DATETIME_VALUE:  // DateTimeValue
			return 0;

			case INT_VALUE:  // IntValue
			case CHART_NUMBER:
			return static_cast<unsigned int>(IntValue);

			case COLOR_VALUE:  // ColorValue
			return ColorValue;

			case CHART_STUDY_SUBGRAPH_VALUES:
			case STUDY_SUBGRAPH_VALUES:
			case CHART_STUDY_VALUES:
			return 0;

			case DOUBLE_VALUE:  // DoubleValue
			return 0;

			case TIME_WITH_TIMEZONE_VALUE:
			return 0;

			case STRING_VALUE:
			case PATH_AND_FILE_NAME_VALUE:
			case FIND_SYMBOL_VALUE:
			return 0;

			case DATE_VALUE_AS_INT: // DateTimeValueAsInt
			case TIME_VALUE_AS_INT: // DateTimeValueAsInt
			case DATETIME_VALUE_AS_INT: // DateTimeValueAsInt
			return 0;

			case TIME_WITH_TIMEZONE_VALUE_AS_INT:
			return 0;

			default:
			case NO_VALUE:
			return 0;
		}
	}

	double GetDouble() const
	{
		switch (ValueType)
		{
			case OHLC_VALUE:  // IndexValue
			case STUDYINDEX_VALUE:  // IndexValue
			case SUBGRAPHINDEX_VALUE:  // IndexValue
			case MOVAVGTYPE_VALUE:  // IndexValue
			case TIME_PERIOD_LENGTH_UNIT_VALUE:
			case STUDYID_VALUE:  // IndexValue
			case CANDLESTICK_PATTERNS_VALUE:
			case CUSTOM_STRING_VALUE:
			case TIMEZONE_VALUE:  // IndexValue
			case ALERT_SOUND_NUMBER_VALUE:
			return static_cast<double>(IndexValue);

			case FLOAT_VALUE:  // FloatValue
			return static_cast<double>(FloatValue);

			case YESNO_VALUE:  // BooleanValue
			return (BooleanValue != 0) ? 1.0 : 0.0;

			case DATE_VALUE:  // DateTimeValue
			case TIME_VALUE:  // DateTimeValue
			case DATETIME_VALUE:  // DateTimeValue
			return DateTimeValue;

			case INT_VALUE:  // IntValue
			case CHART_NUMBER:
			return static_cast<double>(IntValue);

			case COLOR_VALUE:  // ColorValue
			return 0.0;

			case CHART_STUDY_SUBGRAPH_VALUES:
			case STUDY_SUBGRAPH_VALUES:
			case CHART_STUDY_VALUES:
			return 0.0;

			case DOUBLE_VALUE:  // DoubleValue
			return DoubleValue;

			case TIME_WITH_TIMEZONE_VALUE:
			return DateTimeValue;

			case STRING_VALUE:
			case PATH_AND_FILE_NAME_VALUE:
			case FIND_SYMBOL_VALUE:
			return 0.0;

			case DATE_VALUE_AS_INT: // DateTimeValueAsInt
			case TIME_VALUE_AS_INT: // DateTimeValueAsInt
			case DATETIME_VALUE_AS_INT: // DateTimeValueAsInt
			case TIME_WITH_TIMEZONE_VALUE_AS_INT: // DateTimeValueAsInt
			return static_cast<double>(DateTimeValueAsInt);

			default:
			case NO_VALUE:
			return 0.0;
		}
	}

	unsigned int GetInputDataIndex() const
	{
		unsigned int InputDataIndex = GetIndex();

		if (InputDataIndex > ACSIL_MAXIMUM_STUDY_SUBGRAPHS - 1)
			InputDataIndex = ACSIL_MAXIMUM_STUDY_SUBGRAPHS - 1;

		return InputDataIndex;
	}

	unsigned int GetStudyIndex() const
	{
		return GetIndex();
	}

	unsigned int GetSubgraphIndex() const
	{
		unsigned int SubgraphIndex;
		if (ValueType == CHART_STUDY_SUBGRAPH_VALUES
			|| ValueType == STUDY_SUBGRAPH_VALUES)
		{
			SubgraphIndex = static_cast<unsigned int>(ChartStudySubgraphValues.SubgraphIndex);
		}
		else
			SubgraphIndex = GetIndex();

		if (SubgraphIndex > ACSIL_MAXIMUM_STUDY_SUBGRAPHS - 1)
			SubgraphIndex = ACSIL_MAXIMUM_STUDY_SUBGRAPHS - 1;

		return SubgraphIndex;
	}

	unsigned int GetMovAvgType() const
	{
		unsigned int MovAvgTypeValue = GetIndex();
		if (MovAvgTypeValue >= MOVAVGTYPE_NUMBER_OF_AVERAGES)
			MovAvgTypeValue = 0;
		return MovAvgTypeValue;
	}

	unsigned int GetTimePeriodType() const
	{
		return GetIndex();
	}

	unsigned int GetAlertSoundNumber() const
	{
		return GetIndex();
	}

	unsigned int GetCandleStickPatternIndex() const
	{
		return GetIndex();
	}

	unsigned int GetStudyID() const
	{
		if (ValueType == CHART_STUDY_SUBGRAPH_VALUES
			|| ValueType == STUDY_SUBGRAPH_VALUES 
			|| ValueType == CHART_STUDY_VALUES)
		{
			return static_cast<unsigned int>(ChartStudySubgraphValues.StudyID);
		}
		else
			return GetIndex();
	}

	unsigned int GetYesNo() const
	{
		return GetBoolean();
	}

	int GetDate() const
	{
		return GetDateTime().GetDate();
	}

	int GetTime() const
	{
		return GetDateTime().GetTimeInSeconds();
	}

	int GetTimeInMilliseconds() const
	{
		return GetDateTime().GetTimeInMilliseconds();
	}

	void GetChartStudySubgraphValues(int& ChartNumber, int& StudyID, int& SubgraphIndex) const
	{
		ChartNumber = ChartStudySubgraphValues.ChartNumber;
		StudyID = ChartStudySubgraphValues.StudyID;
		SubgraphIndex = ChartStudySubgraphValues.SubgraphIndex;
	}

	s_ChartStudySubgraphValues GetChartStudySubgraphValues() const
	{
		return ChartStudySubgraphValues;
	}

	int GetChartNumber()
	{
		if (ValueType == CHART_STUDY_SUBGRAPH_VALUES 
			|| ValueType == CHART_STUDY_VALUES)
		{
			return ChartStudySubgraphValues.ChartNumber;
		}
		else if (ValueType == CHART_NUMBER)
			return IntValue;
		else
			return GetInt();
	}

	const SCString GetSelectedCustomString()
	{
		SCString TempString;
		if(SelectedCustomInputString != nullptr)
			TempString = SelectedCustomInputString;

		return TempString;
	}

	TimeZonesEnum GetTimeZone()
	{
		unsigned int TimeZone = TIMEZONE_NOT_SPECIFIED;

		if (ValueType == TIMEZONE_VALUE)
			TimeZone = GetIndex();
		else if (ValueType == TIME_WITH_TIMEZONE_VALUE)
			TimeZone = TimeZoneValue;
		else if (ValueType == TIME_WITH_TIMEZONE_VALUE_AS_INT)
			TimeZone = TimeZoneValue;

		if (TimeZone >= NUM_TIME_ZONES)
			TimeZone = TIMEZONE_NOT_SPECIFIED;

		return static_cast<TimeZonesEnum>(TimeZone);
	}

	const char* GetString() const
	{
		if (UsesStringValue() && StringValue != nullptr)
			return StringValue;

		return "Unset";
	}

	const char* GetPathAndFileName()
	{
		if (UsesStringValue() && StringValue != nullptr)
			return StringValue;

		return "";
	}

	const char* GetSymbol()
	{
		if (UsesStringValue() && StringValue != nullptr)
			return StringValue;

		return "";
	}

	s_SCInput_145& SetInputDataIndex(unsigned int Value)
	{
		ValueType = OHLC_VALUE;
		IndexValue = Value;
		return *this;
	}

	s_SCInput_145& SetStudyIndex(unsigned int Value)
	{
		ValueType = STUDYINDEX_VALUE;
		IndexValue = Value;
		return *this;
	}

	s_SCInput_145& SetSubgraphIndex(unsigned int Value)
	{
		ValueType = SUBGRAPHINDEX_VALUE;
		IndexValue = Value;
		return *this;
	}

	s_SCInput_145& SetMovAvgType(unsigned int Value)
	{
		ValueType = MOVAVGTYPE_VALUE;
		IndexValue = Value;
		return *this;
	}

	s_SCInput_145& SetTimePeriodType(unsigned int Value)
	{
		ValueType = TIME_PERIOD_LENGTH_UNIT_VALUE;
		IndexValue = Value;
		return *this;
	}

	s_SCInput_145& SetFloat(float Value)
	{
		ValueType = FLOAT_VALUE;
		FloatValue = Value;
		return *this;
	}

	s_SCInput_145& SetYesNo(unsigned int Value)
	{
		ValueType = YESNO_VALUE;
		BooleanValue = (Value != 0)?1:0;
		return *this;
	}

	s_SCInput_145& SetDate(int Value)
	{
		ValueType = DATE_VALUE;
		SCDateTime DateValue(Value, 0);
		DateTimeValue = DateValue.GetAsDouble();
		return *this;
	}

	s_SCInput_145& SetTime(int Value)
	{
		ValueType = TIME_VALUE;
		SCDateTime TimeValue(0, Value);
		DateTimeValue = TimeValue.GetAsDouble();

		return *this;
	}

	s_SCInput_145& SetTimeAsSCDateTime(const SCDateTime& Time)
	{
		ValueType = TIME_VALUE;
		DateTimeValue = Time.GetTimeAsDouble();
		return *this;
	}

	s_SCInput_145& SetDateTime(const SCDateTime& Value)
	{
		ValueType = DATETIME_VALUE;
		DateTimeValue = Value.GetAsDouble();
		return *this;
	}

	s_SCInput_145& SetInt(int Value)
	{
		ValueType = INT_VALUE;
		IntValue = Value;
		return *this;
	}

	s_SCInput_145& SetIntWithoutTypeChange(int Value)
	{
		switch (ValueType)
		{
		case OHLC_VALUE:  // IndexValue
		case STUDYINDEX_VALUE:  // IndexValue
		case SUBGRAPHINDEX_VALUE:  // IndexValue
		case MOVAVGTYPE_VALUE:  // IndexValue
		case TIME_PERIOD_LENGTH_UNIT_VALUE:
		case STUDYID_VALUE:  // IndexValue
		case CANDLESTICK_PATTERNS_VALUE:
		case CUSTOM_STRING_VALUE:
		case TIMEZONE_VALUE:  // IndexValue
		case ALERT_SOUND_NUMBER_VALUE:
			IndexValue = Value;
			break;

		case FLOAT_VALUE:  // FloatValue
			FloatValue = static_cast<float>(Value);
			break;

		case YESNO_VALUE:  // BooleanValue
			BooleanValue = ((Value != 0.0) ? 1 : 0);
			break;

		case DATE_VALUE:  // DateTimeValue
		case TIME_VALUE:  // DateTimeValue
		case DATETIME_VALUE:  // DateTimeValue
			DateTimeValue = static_cast<double>(Value);
			break;

		case INT_VALUE:  // IntValue
		case CHART_NUMBER:
			IntValue = Value;
			break;

		case COLOR_VALUE:  // ColorValue
			ColorValue = static_cast<unsigned int>(Value);
			break;

		case CHART_STUDY_SUBGRAPH_VALUES:
		case STUDY_SUBGRAPH_VALUES:
		case CHART_STUDY_VALUES:
			break;

		case DOUBLE_VALUE:  // DoubleValue
			DoubleValue = static_cast<double>(Value);
			break;

		case TIME_WITH_TIMEZONE_VALUE:
			DateTimeValue = static_cast<double>(Value);
			break;

		case STRING_VALUE:
		case PATH_AND_FILE_NAME_VALUE:
		case FIND_SYMBOL_VALUE:
			break;

		case DATE_VALUE_AS_INT: // DateTimeValueAsInt
		case TIME_VALUE_AS_INT: // DateTimeValueAsInt
		case DATETIME_VALUE_AS_INT: // DateTimeValueAsInt
		case TIME_WITH_TIMEZONE_VALUE_AS_INT: // DateTimeValueAsInt
			DateTimeValueAsInt = Value;
			break;

		default:
		case NO_VALUE:
			break;
		}

		return *this;
	}

	s_SCInput_145& SetStudyID(unsigned int Value)
	{
		ValueType = STUDYID_VALUE;
		IndexValue = Value;
		return *this;
	}

	s_SCInput_145& SetColor(unsigned int Color)
	{
		ValueType = COLOR_VALUE;
		ColorValue = Color;
		return *this;
	}

	s_SCInput_145& SetColor(unsigned char Red, unsigned char Green, unsigned char Blue)
	{
		return SetColor(RGB_COLOR(Red, Green, Blue));
	}

	s_SCInput_145& SetAlertSoundNumber(unsigned int Value)
	{
		ValueType = ALERT_SOUND_NUMBER_VALUE;
		IndexValue = Value;
		return *this;
	}

	s_SCInput_145& SetCandleStickPatternIndex(unsigned int Value)
	{
		ValueType = CANDLESTICK_PATTERNS_VALUE;
		IndexValue = Value;
		return *this;
	}

	s_SCInput_145& SetChartStudySubgraphValues(int ChartNumber, int StudyID, int SubgraphIndex)
	{
		ValueType = CHART_STUDY_SUBGRAPH_VALUES;
		ChartStudySubgraphValues.ChartNumber = ChartNumber;
		ChartStudySubgraphValues.StudyID = StudyID;
		ChartStudySubgraphValues.SubgraphIndex = SubgraphIndex;
		return *this;
	}

	s_SCInput_145& SetChartNumber(int ChartNumber)
	{
		ValueType = CHART_NUMBER;
		IntValue = ChartNumber;
		return *this;
	}

	s_SCInput_145& SetStudySubgraphValues(int StudyID, int SubgraphIndex)
	{
		ValueType = STUDY_SUBGRAPH_VALUES;
		ChartStudySubgraphValues.StudyID = StudyID;
		ChartStudySubgraphValues.SubgraphIndex = SubgraphIndex;
		return *this;
	}

	s_SCInput_145& SetChartStudyValues(int ChartNumber, int StudyID)
	{
		ValueType = CHART_STUDY_VALUES;
		ChartStudySubgraphValues.ChartNumber = ChartNumber;
		ChartStudySubgraphValues.StudyID = StudyID;
		return *this;
	}

	s_SCInput_145& SetCustomInputIndex(unsigned int Value)
	{
		ValueType = CUSTOM_STRING_VALUE;
		IndexValue = Value;
		return *this;
	}

	s_SCInput_145& SetDouble(double Value)
	{
		ValueType = DOUBLE_VALUE;
		DoubleValue = Value;
		return *this;
	}

	s_SCInput_145& SetDoubleWithoutTypeChange(double Value)
	{
		switch (ValueType)
		{
		case OHLC_VALUE:  // IndexValue
		case STUDYINDEX_VALUE:  // IndexValue
		case SUBGRAPHINDEX_VALUE:  // IndexValue
		case MOVAVGTYPE_VALUE:  // IndexValue
		case TIME_PERIOD_LENGTH_UNIT_VALUE:
		case STUDYID_VALUE:  // IndexValue
		case CANDLESTICK_PATTERNS_VALUE:
		case CUSTOM_STRING_VALUE:
		case TIMEZONE_VALUE:  // IndexValue
		case ALERT_SOUND_NUMBER_VALUE:
			IndexValue = static_cast<int>(Value);
			break;

		case FLOAT_VALUE:  // FloatValue
			FloatValue = static_cast<float>(Value);
			break;

		case YESNO_VALUE:  // BooleanValue
			BooleanValue = ((Value != 0.0) ? 1 : 0);
			break;

		case DATE_VALUE:  // DateTimeValue
		case TIME_VALUE:  // DateTimeValue
		case DATETIME_VALUE:  // DateTimeValue
			DateTimeValue = Value;
			break;

		case INT_VALUE:  // IntValue
		case CHART_NUMBER:
			IntValue = static_cast<int>(Value);
			break;

		case COLOR_VALUE:  // ColorValue
			ColorValue = static_cast<unsigned int>(Value);
			break;

		case CHART_STUDY_SUBGRAPH_VALUES:
		case STUDY_SUBGRAPH_VALUES:
		case CHART_STUDY_VALUES:
			break;

		case DOUBLE_VALUE:  // DoubleValue
			DoubleValue = Value;
			break;

		case TIME_WITH_TIMEZONE_VALUE:
			DateTimeValue = Value;
			break;

		case STRING_VALUE:
		case PATH_AND_FILE_NAME_VALUE:
		case FIND_SYMBOL_VALUE:
			break;

		case DATE_VALUE_AS_INT: // DateTimeValueAsInt
		case TIME_VALUE_AS_INT: // DateTimeValueAsInt
		case DATETIME_VALUE_AS_INT: // DateTimeValueAsInt
		case TIME_WITH_TIMEZONE_VALUE_AS_INT: // DateTimeValueAsInt
			DateTimeValueAsInt = static_cast<int64_t>(Value);
			break;

		default:
		case NO_VALUE:
			break;
		}

		return *this;
	}

	s_SCInput_145& SetTimeZone(TimeZonesEnum Value)
	{
		ValueType = TIMEZONE_VALUE;
		IndexValue = Value;
		return *this;
	}

	s_SCInput_145& SetTimeWithTimeZone(int ValueTime, TimeZonesEnum ValueTimeZone)
	{
		ValueType = TIME_WITH_TIMEZONE_VALUE;
		DateTimeValue = SCDateTime(0, ValueTime).GetTimeAsDouble();
		TimeZoneValue = ValueTimeZone;
		return *this;
	}

	s_SCInput_145& SetString(const char* Value)
	{
		ClearString();

		size_t StringLength = 0;
		if (Value != nullptr)
			StringLength = strlen(Value);

		if (StringLength != 0)
		{
			size_t NumBytes = StringLength + 1;

			char* NewString = (char*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, NumBytes);

			if (NewString != nullptr)
			{
				#if __STDC_WANT_SECURE_LIB__
				strcpy_s(NewString, NumBytes, Value);
				#else
				strcpy(NewString, Value);
				#endif
				StringValue = NewString;
			}
		}

		ValueType = STRING_VALUE;

		//if (StringLength > 0 && StringValue != nullptr)
			StringModified = true;

		return *this;
	}

	void ClearString()
	{
		if (UsesStringValue() && StringModified && StringValue != nullptr)
			HeapFree(GetProcessHeap(), 0, (char*)StringValue);

		StringModified = false;

		StringValue = nullptr;
	}

	s_SCInput_145& SetPathAndFileName(const char* PathAndFileName)
	{
		SetString(PathAndFileName);
		ValueType = PATH_AND_FILE_NAME_VALUE;
		return *this;
	}

	s_SCInput_145& SetSymbol(const char* Symbol)
	{
		SetString(Symbol);
		ValueType = FIND_SYMBOL_VALUE;
		return *this;
	}

	void SetFloatLimits(float Min, float Max)
	{
		FloatValueMin = Min;
		FloatValueMax = Max;
	}

	void SetDateTimeLimits(SCDateTime Min, SCDateTime Max)
	{
		DateTimeValueMin = Min.GetAsDouble();
		DateTimeValueMax = Max.GetAsDouble();
	}

	void SetIntLimits(int Min, int Max)
	{
		IntValueMin = Min;
		IntValueMax = Max;
	}

	void SetDoubleLimits(double Min, double Max)
	{
		DoubleValueMin = Min;
		DoubleValueMax = Max;
	}

	void SetCustomInputStrings(const char* p_CustomStrings)
	{
		if(InternalSetCustomStrings != nullptr)
		{
			InternalSetCustomStrings(InputIndex, p_CustomStrings);
			ValueType = CUSTOM_STRING_VALUE;
		}
	}

	void SetDescription(const char* Description)
	{
		if(InternalSetDescription != nullptr && Description != nullptr)
			InternalSetDescription(InputIndex, Description);
	}
};

typedef c_ArrayWrapper<s_SCInput_145> SCInput145Array;
typedef s_SCInput_145& SCInputRef;

/*==========================================================================*/

struct s_Parabolic //Reviewed 
{
	s_Parabolic(SCBaseDataRef BaseDataIn, SCSubgraphRef Out, SCDateTimeArrayRef BaseDateTimeIn, int Index, t_ChartArrayDataType InStartAccelFactor, t_ChartArrayDataType InAccelIncrement, t_ChartArrayDataType InMaxAccelFactor, unsigned int InAdjustForGap, int InputDataHighIndex = SC_HIGH, int InputDataLowIndex = SC_LOW)
		: m_BaseDataIn(BaseDataIn),
		m_Out(Out),
		m_BaseDateTimeIn(BaseDateTimeIn),
		m_Index(Index),
		m_InStartAccelFactor(InStartAccelFactor),
		m_InAccelIncrement(InAccelIncrement),
		m_InMaxAccelFactor(InMaxAccelFactor),
		m_InAdjustForGap(InAdjustForGap),
		m_InputDataHighIndex(InputDataHighIndex),
		m_InputDataLowIndex(InputDataLowIndex)
	{
	}

	SCBaseDataRef m_BaseDataIn;
	SCSubgraphRef m_Out;
	SCDateTimeArrayRef m_BaseDateTimeIn;
	int m_Index = 0;
	t_ChartArrayDataType m_InStartAccelFactor = 0;
	t_ChartArrayDataType m_InAccelIncrement = 0;
	t_ChartArrayDataType m_InMaxAccelFactor = 0;
	unsigned int m_InAdjustForGap = 0;
	int m_InputDataHighIndex = 0;
	int m_InputDataLowIndex = 0;

	inline t_ChartArrayDataType BaseDataHigh(int Index)
	{
		return m_BaseDataIn[m_InputDataHighIndex][Index];
	}

	inline t_ChartArrayDataType BaseDataLow(int Index)
	{
		return m_BaseDataIn[m_InputDataLowIndex][Index];
	}
};

/*==========================================================================*/

struct s_NumericInformationGraphDrawTypeConfig //Reviewed 
{
	static const int NUMBER_OF_THRESHOLDS = 3;
	uint32_t TextBackgroundColor = COLOR_BLACK;
	uint8_t TransparentTextBackground = true;
	uint8_t LabelsOnRight = false;
	uint8_t AllowLabelOverlap = false;
	uint8_t DrawGridlines = true;
	int GridlineStyleSubgraphIndex = -1;
	int FontSize = 0;
	uint8_t ShowPullback = false;
	uint8_t Reserved1 = 0;
	uint8_t HideLabels = false;
	uint8_t Reserved2 = 0;
	int ValueFormat[ACSIL_MAXIMUM_STUDY_SUBGRAPHS] = {};
	int SubgraphOrder[ACSIL_MAXIMUM_STUDY_SUBGRAPHS] = {};
	uint8_t ColorBackgroundBasedOnValuePercent = false;
	int DetermineMaxMinForBackgroundColoringFrom = 0;
	t_ChartArrayDataType HighestValue[ACSIL_MAXIMUM_STUDY_SUBGRAPHS] = {};
	t_ChartArrayDataType LowestValue[ACSIL_MAXIMUM_STUDY_SUBGRAPHS] = {};
	t_ChartArrayDataType PercentCompareThresholds[NUMBER_OF_THRESHOLDS] = {};
	uint32_t Range3UpColor = COLOR_BLACK;
	uint32_t Range2UpColor = COLOR_BLACK;
	uint32_t Range1UpColor = COLOR_BLACK;
	uint32_t Range0UpColor = COLOR_BLACK;
	uint32_t Range0DownColor = COLOR_BLACK;
	uint32_t Range1DownColor = COLOR_BLACK;
	uint32_t Range2DownColor = COLOR_BLACK;
	uint32_t Range3DownColor = COLOR_BLACK;
	uint8_t DifferentPullbackAndLabelsColor = false;
	uint32_t PullbackAndLabelsColor = COLOR_WHITE;
	uint8_t ColorPullbackBackgroundBasedOnPositiveNegative = false;
	uint8_t UseDefaultNumberFormattingForAllSubgraphs = false;
	std::vector<t_ChartArrayDataType> DailyHighestValue[ACSIL_MAXIMUM_STUDY_SUBGRAPHS]; //cannot safely be used by ACSIL
	std::vector<t_ChartArrayDataType> DailyLowestValue[ACSIL_MAXIMUM_STUDY_SUBGRAPHS]; //cannot safely be used by ACSIL
	SCDateTimeMS DateTimeOfHigh;
	SCDateTimeMS DateTimeOfLow;
	int VolumeDisplayMultiplierIndex = 0;

	s_NumericInformationGraphDrawTypeConfig()
	{
		for (int Index = 0; Index < ACSIL_MAXIMUM_STUDY_SUBGRAPHS; Index++)
		{
			SubgraphOrder[Index] = Index;
			ValueFormat[Index] = VALUEFORMAT_INHERITED;
			HighestValue[Index] = -MAX_CHART_DATA_VALUE;
			LowestValue[Index] = MAX_CHART_DATA_VALUE;
		}
		
	}
};

/*==========================================================================*/
struct s_ACSOpenChartParameters // Reviewed
{
	const static int CURRENT_VERSION = 5;
	const int Version = CURRENT_VERSION;

	int PriorChartNumber = 0;  // This gets checked first, 0 is unknown

	ChartDataTypeEnum ChartDataType = NO_DATA_TYPE;
	SCString Symbol;

	IntradayBarPeriodTypeEnum IntradayBarPeriodType = IBPT_DAYS_MINS_SECS;
	int IntradayBarPeriodLength = 0;

	SCDateTime SessionStartTime;
	SCDateTime SessionEndTime;
	SCDateTime EveningSessionStartTime;
	SCDateTime EveningSessionEndTime;

	int DaysToLoad = 0;

	int IntradayBarPeriodParm2 = 0;
	int IntradayBarPeriodParm3 = 0;

	int IntradayBarPeriodParm4 = 0;  // Unused

	HistoricalChartBarPeriodEnum HistoricalChartBarPeriod
		= HISTORICAL_CHART_PERIOD_DAYS;

	int ChartLinkNumber = 0;

	int ContinuousFuturesContractOption = CFCO_NONE;  // ContinuousFuturesContractOptionsEnum

	int LoadWeekendData = 1;

	int HistoricalChartBarPeriodLengthInDays = 1;

	int UseEveningSession = 1;
	int HideNewChart = 0;

	int16_t AlwaysOpenNewChart = 0;
	int16_t IsNewChart = 0;
	int16_t IncludeColumnsWithNoData = 0;
	int16_t UpdatePriorChartNumberParametersToMatch = 0;

	SCString ChartTimeZone;
	int UseExactMatchForDaysToLoad = 0;

};

namespace n_ACSIL
{

struct s_BarPeriod // Reviewed
{
	ChartDataTypeEnum ChartDataType = NO_DATA_TYPE;
	IntradayBarPeriodTypeEnum IntradayChartBarPeriodType = IBPT_DAYS_MINS_SECS;
	int IntradayChartBarPeriodParameter1 = 0;
	int IntradayChartBarPeriodParameter2 = 0;
	int IntradayChartBarPeriodParameter3 = 0;
	int IntradayChartBarPeriodParameter4 = 0;
	HistoricalChartBarPeriodEnum HistoricalChartBarPeriodType = HISTORICAL_CHART_PERIOD_DAYS;
	int HistoricalChartDaysPerBar = 0;
	SCString ACSILCustomChartStudyName;

	s_BarPeriod()
	{
	}

	int AreRangeBars()
	{
		return
			(IntradayChartBarPeriodType == IBPT_RANGE_IN_TICKS_STANDARD
				|| IntradayChartBarPeriodType == IBPT_RANGE_IN_TICKS_NEWBAR_ON_RANGEMET
				|| IntradayChartBarPeriodType == IBPT_RANGE_IN_TICKS_TRUE
				|| IntradayChartBarPeriodType == IBPT_RANGE_IN_TICKS_FILL_GAPS
				|| IntradayChartBarPeriodType == IBPT_RANGE_IN_TICKS_OPEN_EQUAL_CLOSE
				|| IntradayChartBarPeriodType == IBPT_RANGE_IN_TICKS_NEW_BAR_ON_RANGE_MET_OPEN_EQUALS_PRIOR_CLOSE
			)
			? 1 : 0;
	}

	int AreRenkoBars()
	{
		return
			(IntradayChartBarPeriodType == IBPT_RENKO_IN_TICKS
				|| IntradayChartBarPeriodType == IBPT_FLEX_RENKO_IN_TICKS
				|| IntradayChartBarPeriodType == IBPT_FLEX_RENKO_IN_TICKS_INVERSE_SETTINGS
				|| IntradayChartBarPeriodType == IBPT_ALIGNED_RENKO
			)
			? 1 : 0;
	}

};

struct s_ChartSessionTimes // Reviewed
{
	SCDateTime StartTime;
	SCDateTime EndTime;
	SCDateTime EveningStartTime;
	SCDateTime EveningEndTime;

	int UseEveningSessionTimes = 0;
	int NewBarAtSessionStart = 0;
	int LoadWeekendDataSetting = 0;
};

struct s_HTTPHeader // Reviewed
{
	SCString Name;
	SCString Value;
};

struct s_WriteBarAndStudyDataToFile // Reviewed
{
	int StartingIndex = 0;
	SCString OutputPathAndFileName;
	int IncludeHiddenStudies = 0;
	int IncludeHiddenSubgraphs = 0;
	int AppendOnlyToFile = 0;
	int IncludeLastBar = 0;
	int UseUTCTime = 0;
	int WriteStudyData = 1;
	int UseTabDelimiter = 0;//0 means use commas
	int RenkoBarsReplaceHighLowWithRenkoOpenClose = 0;
};


struct s_LineUntilFutureIntersection // Reviewed
{
	int StartBarIndex = 0;

	//This variable can be set to the chart bar index where the future intersection line needs to stop. Once this is set to a nonzero value, the line stops at that index and does not extend. When EndBarIndex is set, the ending chart bar index is controlled by the study directly.
	int EndBarIndex = 0;

	int LineIDForBar = 0;
	t_ChartArrayDataType LineValue = 0;
	t_ChartArrayDataType LineValue2ForRange = 0;
	int UseLineValue2 = 0;
	uint32_t LineColor = 0;
	uint16_t LineWidth = 0;
	uint16_t LineStyle = 0;
	int DrawValueLabel = 0;
	int DrawNameLabel = 0;
	SCString NameLabel;
	int AlwaysExtendToEndOfChart = 0;
	int TransparencyLevel = 50;
	int PerformCloseCrossoverComparison = 0;
};

struct s_StudyProfileInformation // Reviewed
{
	SCDateTime m_StartDateTime;
	int64_t m_NumberOfTrades = 0;
	t_Int64QuantityType m_Volume = 0;
	t_Int64QuantityType m_BidVolume = 0;
	t_Int64QuantityType m_AskVolume = 0;

	int m_TotalTPOCount = 0;

	t_ChartArrayDataType m_OpenPrice = 0;
	t_ChartArrayDataType m_HighestPrice = 0;
	t_ChartArrayDataType m_LowestPrice = 0;
	t_ChartArrayDataType m_LastPrice = 0;

	t_ChartArrayDataType m_TPOMidpointPrice = 0;
	t_ChartArrayDataType m_TPOMean = 0;
	t_ChartArrayDataType m_TPOStdDev = 0;
	t_ChartArrayDataType m_TPOErrorOfMean = 0;
	t_ChartArrayDataType m_TPOPOCPrice = 0;
	t_ChartArrayDataType m_TPOValueAreaHigh = 0;
	t_ChartArrayDataType m_TPOValueAreaLow = 0;
	int64_t m_TPOCountAbovePOC = 0;
	int64_t m_TPOCountBelowPOC = 0;

	t_ChartArrayDataType m_VolumeMidpointPrice = 0;
	t_ChartArrayDataType m_VolumePOCPrice = 0;
	t_ChartArrayDataType m_VolumeValueAreaHigh = 0;
	t_ChartArrayDataType m_VolumeValueAreaLow = 0;
	t_Int64QuantityType m_VolumeAbovePOC = 0;
	t_Int64QuantityType m_VolumeBelowPOC = 0;
	double m_POCAboveBelowVolumeImbalancePercent = 0;
	t_Int64QuantityType m_VolumeAboveLastPrice = 0;
	t_Int64QuantityType m_VolumeBelowLastPrice = 0;
	t_Int64QuantityType m_BidVolumeAbovePOC = 0;
	t_Int64QuantityType m_BidVolumeBelowPOC = 0;
	t_Int64QuantityType m_AskVolumeAbovePOC = 0;
	t_Int64QuantityType m_AskVolumeBelowPOC = 0;
	t_Int64QuantityType m_VolumeTimesPriceInTicks = 0;
	int64_t m_TradesTimesPriceInTicks = 0;
	int64_t m_TradesTimesPriceSquaredInTicks = 0;

	t_ChartArrayDataType m_IBRHighPrice = 0;
	t_ChartArrayDataType m_IBRLowPrice = 0;

	t_ChartArrayDataType m_OpeningRangeHighPrice = 0;
	t_ChartArrayDataType m_OpeningRangeLowPrice = 0;

	t_ChartArrayDataType m_VolumeWeightedAveragePrice = 0;
	int m_MaxTPOBlocksCount = 0;

	int m_TPOCountMaxDigits = 0;

	uint8_t m_ColumnsDisplayStyle = 0;

	uint8_t m_EveningSession = false;

	t_ChartArrayDataType m_AverageSubPeriodRange = 0;
	int32_t m_RotationFactor = 0;

	t_Int64QuantityType m_VolumeAboveTPOPOC = 0;
	t_Int64QuantityType m_VolumeBelowTPOPOC = 0;
	SCDateTime m_EndDateTime;

	uint32_t m_BeginIndex = 0;
	uint32_t m_EndIndex = 0;
};

struct s_TradeStatistics // Reviewed
{
	double ClosedTradesProfitLoss = 0;
	double ClosedTradesTotalProfit = 0;
	double ClosedTradesTotalLoss = 0;
	double ProfitFactor = 0;
	double HighestCumulativeProfit = 0;
	double LowestCumulativeLoss = 0;
	double MaximumRunup = 0;
	double MaximumDrawdown = 0;
	double MaximumFlatToFlatTradeOpenProfit = 0;
	double MaximumFlatToFlatTradeOpenLoss = 0;
	double AverageTradeOpenProfit = 0;
	double AverageTradeOpenLoss = 0;
	double AverageWinningTradeOpenProfit = 0;
	double AverageWinningTradeOpenLoss = 0;
	double AverageLosingTradeOpenProfit = 0;
	double AverageLosingTradeOpenLoss = 0;
	double MaximumTradeOpenProfit = 0;
	double MaximumTradeOpenLoss = 0;
	double HighestPriceDuringPositions = 0;
	double LowestPriceDuringPositions = 0;
	double TotalCommissions = 0;
	int32_t TotalTrades = 0;
	int32_t TotalFlatToFlatTrades = 0;
	t_Int32QuantityType TotalFilledQuantity = 0;
	double PercentProfitable = 0;
	double FlatToFlatPercentProfitable = 0;
	int32_t WinningTrades = 0;
	int32_t WinningFlatToFlatTrades = 0;
	int32_t LosingTrades = 0;
	int32_t LosingFlatToFlatTrades = 0;
	int32_t LongTrades = 0;
	int32_t LongFlatToFlatTrades = 0;
	int32_t ShortTrades = 0;
	int32_t ShortFlatToFlatTrades = 0;
	double AverageTradeProfitLoss = 0;
	double AverageFlatToFlatTradeProfitLoss = 0;
	double AverageWinningTrade = 0;
	double AverageFlatToFlatWinningTrade = 0;
	double AverageLosingTrade = 0;
	double AverageFlatToFlatLosingTrade = 0;
	double AverageProfitFactor = 0;
	double AverageFlatToFlatProfitFactor = 0;
	double LargestWinningTrade = 0;
	double LargestFlatToFlatWinningTrade = 0;
	double LargestLosingTrade = 0;
	double LargestFlatToFlatLosingTrade = 0;
	double LargestWinnerPercentOfProfit = 0;
	double LargestFlatToFlatWinnerPercentOfProfit = 0;
	double LargestLoserPercentOfLoss = 0;
	double LargestFlatToFlatLoserPercentOfLoss = 0;
	int32_t MaxConsecutiveWinners = 0;
	int32_t MaxConsecutiveLosers = 0;
	int32_t AverageTimeInTrades = 0;// In seconds
	int32_t AverageTimeInWinningTrades = 0;// In seconds
	int32_t AverageTimeInLosingTrades = 0;// In seconds
	int32_t LongestHeldWinningTrade = 0;// In seconds
	int32_t LongestHeldLosingTrade = 0;// In seconds
	t_Int32QuantityType TotalQuantity = 0;
	t_Int32QuantityType WinningQuantity = 0;
	t_Int32QuantityType LosingQuantity = 0;
	t_ChartArrayDataType AverageQuantityPerTrade = 0;
	t_ChartArrayDataType AverageQuantityPerFlatToFlatTrade = 0;
	t_ChartArrayDataType AverageQuantityPerWinningTrade = 0;
	t_ChartArrayDataType AverageQuantityPerFlatToFlatWinningTrade = 0;
	t_ChartArrayDataType AverageQuantityPerLosingTrade = 0;
	t_ChartArrayDataType AverageQuantityPerFlatToFlatLosingTrade = 0;
	t_Int32QuantityType LargestTradeQuantity = 0;
	t_Int32QuantityType LargestFlatToFlatTradeQuantity = 0;
	t_Int32QuantityType MaximumOpenPositionQuantity = 0;
	double LastTradeProfitLoss = 0;
	t_Int32QuantityType LastTradeQuantity = 0;
	int32_t NumberOfOpenTrades = 0;
	t_Int32QuantityType OpenTradesOpenQuantity = 0;
	double OpenTradesAverageEntryPrice = 0;
	SCDateTime	LastFillDateTime;
	SCDateTime	LastEntryDateTime;
	SCDateTime	LastExitDateTime;
	t_Int32QuantityType TotalBuyQuantity = 0;
	t_Int32QuantityType TotalSellQuantity = 0;

	double ClosedFlatToFlatTradesProfitLoss = 0;
};

struct s_ChartReplayParameters // Reviewed
{
	int ChartNumber = 0;
	t_ChartArrayDataType ReplaySpeed = 1;
	SCDateTimeMS StartDateTime;
	int SkipEmptyPeriods = 0;
	n_ACSIL::ChartReplayModeEnum ReplayMode = REPLAY_MODE_UNSET;
	int ClearExistingTradeSimulationDataForSymbolAndTradeAccount = 1;
	n_ACSIL::ChartsToReplayEnum ChartsToReplay = CHARTS_TO_REPLAY_UNSET;
	t_ChartArrayDataType ProcessingStepInSeconds = 0;// Added in version 2815
};

struct s_AddStudy // Reviewed
{
	// The chart number to add the study to.  This needs to be within the
	// same Chartbook as the study function which is adding the study.
	int ChartNumber = 0;

	// The configured study identifier to add if it is a built-in study.  The
	// study identifiers are specified in c_Graph::Configure.  When adding an
	// advanced custom study this needs to be zero. The study identifiers will
	// be visible in an upcoming release through the Study Settings window.
	int StudyID = 0;

	// In the case of when adding an advanced custom study, this string
	// specifies the DLL filename without extension, followed by a dot (.)
	// character, and the function name to be added.  When both StudyID and
	// CustomStudyFileAndFunctionName have not been set and are at default
	// values, then sc.AddStudy returns 0.

	// This method can also be used to add built-in studies. In this case
	// the DLL file name and function name can be determined through the
	// DLLName.FunctionName setting in the Study Settings window for the
	// study. Example: SierraChartStudies_64.scsf_MovingAverageBlock 
	SCString CustomStudyFileAndFunctionName;

	// This will be set as the short name for the added study.  This can be
	// used to get the ID for the study later using sc.GetStudyIDByName.
	SCString ShortName;
};

struct s_MarketOrderData // Reviewed
{
	t_MarketDataQuantity OrderQuantity = 0;
	uint64_t OrderID = 0;
};

struct s_TradeAccountDataFields // Reviewed
{
	SCString m_TradeAccount;
	uint8_t m_IsSimulated = 0;
	SCString m_CurrencyCode;
	double m_CurrentCashBalance = 0;
	uint64_t m_TransactionIdentifierForCashBalanceAdjustment = 0;
	double m_AvailableFundsForNewPositions = 0;
	double m_MarginRequirement = 0;
	double m_MarginRequirementFull = 0;
	double m_MarginRequirementFullPositionsOnly = 0;
	double m_PeakMarginRequirement = 0;
	double m_AccountValue = 0;
	double m_OpenPositionsProfitLoss = 0;
	double m_DailyProfitLoss = 0;
	double m_CalculatedDailyNetLossLimitInAccountCurrency = 0;
	double m_TrailingAccountValueAtWhichToNotAllowNewPositions = 0;
	uint8_t m_DailyNetLossLimitHasBeenReached =  0;
	uint8_t m_IsUnderRequiredMargin = 0;
	uint8_t m_IsUnderRequiredAccountValue =  0;
	uint8_t m_TradingIsDisabled = 0;
	uint8_t m_ClosePositionsAtEndOfDay = 0;
	SCString m_Description;

	//2940
	double m_EndOfDayNetLiquidatingValueFromImportFile = 0;
	SCString m_IntroducingBroker;
	double m_OpenPositionsProfitLossBasedOnSettlementPrice = 0.0;
	SCDateTime m_LastOrderActivityDateTime;

};

struct s_GraphicsColor
{
	s_GraphicsColor() {}

	union u_Color
	{
		u_Color() {}

		uint32_t RawColor = RGB_COLOR(0, 0, 0);
		struct s_ColorComponents
		{
			s_ColorComponents() {}
			uint8_t Red = 0;
			uint8_t Green = 0;
			uint8_t Blue = 0;
			uint8_t Alpha = 0;

		} RGB;
	} Color;

	void SetRGB(const int32_t Red, const int32_t Green, const int32_t Blue)
	{
		Color.RGB.Red = static_cast<uint8_t>(Red);
		Color.RGB.Green = static_cast<uint8_t>(Green);
		Color.RGB.Blue = static_cast<uint8_t>(Blue);
	}

	void SetColorValue(const uint32_t ColorValue)
	{
		Color.RawColor = ColorValue;
	}
};

struct s_GraphicsPen
{
	s_GraphicsPen() {}

	enum class e_PenStyle
	{
		PEN_STYLE_SOLID = 0
		, PEN_STYLE_DASH = 1
		, PEN_STYLE_DOT = 2
		, PEN_STYLE_DASHDOT = 3
		, PEN_STYLE_DASHDOTDOT = 4
		, PEN_STYLE_NULL = 5
	}

	m_PenStyle = e_PenStyle::PEN_STYLE_SOLID;
	s_GraphicsColor m_PenColor;
	int32_t m_Width = 1;
};

struct s_GraphicsBrush
{
	s_GraphicsBrush() {}

	enum e_BrushType
	{
		BRUSH_TYPE_NULL,
		BRUSH_TYPE_SOLID,
		BRUSH_TYPE_STOCK,
		BRUSH_TYPE_SYSTEM_COLOR
	} m_BrushType = BRUSH_TYPE_SOLID;

	s_GraphicsColor m_BrushColor;
	int m_SystemColor = 0;

	int	m_BrushStockType = 0;

};

struct s_GraphicsFont
{
	s_GraphicsFont() {}

	SCString m_FaceName = "Arial";
	int m_Height = 10; //In Points
	int m_Weight = FW_NORMAL; // 
	uint8_t m_IsItalic = false;
	uint8_t m_IsUnderline = false;
	int m_Angle = 0;

	/* Font Weights
	#define FW_DONTCARE         0
	#define FW_THIN             100
	#define FW_EXTRALIGHT       200
	#define FW_LIGHT            300
	#define FW_NORMAL           400
	#define FW_MEDIUM           500
	#define FW_SEMIBOLD         600
	#define FW_BOLD             700
	#define FW_EXTRABOLD        800
	#define FW_HEAVY            900
	*/
};

struct s_GraphicsRectangle
{
	s_GraphicsRectangle() {}

	int    Left = 0;
	int    Top = 0;
	int    Right = 0;
	int    Bottom = 0;
};

struct s_GraphicsPoint
{
	s_GraphicsPoint() {}
	int X = 0;
	int Y = 0;
};

struct s_GraphicsSize
{
	s_GraphicsSize() {}
	int Width = 0;
	int Height = 0;
};

struct s_CustomStudyInformation
{
	SCString DLLFilePath;
	SCString DLLFileName;
	SCString DLLFunctionName;
	SCString StudyOriginalName;
};

}  // namespace n_ACSIL

#endif
