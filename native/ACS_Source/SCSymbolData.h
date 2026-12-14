#ifndef _SCSYMBOLDATA_H_
#define _SCSYMBOLDATA_H_

#include "ACSILTypes.h"

typedef uint32_t t_Volume;

#pragma pack(push, 8)


enum TickDirectionEnum
{ DOWN_TICK = -1
, NO_TICK_DIRECTION = 0
, UP_TICK = 1
};

// This structure is used in ACSIL studies.  Therefore, back compatibility
// needs to be maintained.
struct s_SCBasicSymbolData
{

	double DailyOpen = 0;
	double DailyHigh = 0;
	double DailyLow = 0;
	double LastTradePrice = 0;
	double LastTradeVolume = 0;
	double Bid = 0;
	double Ask = 0;
	t_MarketDataQuantity AskQuantity = 0;
	t_MarketDataQuantity BidQuantity = 0;
	double CurrencyValuePerTick = 0;
	double SettlementPrice = 0;

	// This must correspond to the pricing format actually used after the
	// price values are adjusted by the DisplayPriceMultiplier.
	double TickSize = 0;

	double AccumulatedLastTradeVolume = 0;
	double DisplayPriceMultiplier = 1;
	double LowLimitPrice = 0;
	double HighLimitPrice = 0;
	double DailyVolume = 0;
	double EarningsPerShare = 0;
	double StrikePrice = 0;
	double ContractSize = 0;
	double BuyRolloverInterest = 0;
	double SellRolloverInterest = 0;

	double DailyBidVolume = 0;
	double DailyAskVolume = 0;

	// Standard Sierra Chart price format code.  This must correspond to the
	// pricing format actually used after the price values are adjusted by
	// the DisplayPriceMultiplier.
	int PriceFormat = -1;

	int DailyNumberOfTrades = 0;
	SCDateTime LastTradeDateTime;
	int32_t TickDirection = NO_TICK_DIRECTION;  // TickDirectionEnum
	int32_t LastTradeAtSamePrice = 0;

	uint8_t TradeIndicator = 0;

	uint8_t TradingStatus = 0;

	uint8_t LastTradeAtBidAsk = 0;// can be SC_TS_BID or SC_TS_ASK

	uint8_t VolumeValueFormat = 0;

	uint32_t OpenInterest = 0;
	uint32_t SharesOutstanding = 0;

	int32_t NumberOfTradesAtCurrentPrice = 0;

	SCDateTime LastBidAskUpdateDateTime;

	SCDateTime LastTradingDateForFutures;


	// The Date value (SCDateTime) that the current values in the
	// BasicSymbolData object are for.  This is going to be what is
	// considered the trading day date.  So this will be the following day in
	// the case when the trading begins in the prior day at the beginning of
	// the evening session.
	SCDateTime TradingDayDate;

	SCDateTimeMS LastMarketDepthUpdateDateTime;

	SCDateTime SettlementPriceDate;
	SCDateTime DailyOpenPriceDate;
	SCDateTime DailyHighPriceDate;
	SCDateTime DailyLowPriceDate;
	SCDateTime DailyVolumeDate;

	SCDateTime RolloverDate;

	uint64_t MostRecentTimeAndSalesRecordSequenceNumber = 0;

	struct s_ImbalanceData
	{
		SCDateTime DateTimeUTC;
		double MatchingQuantity = 0;
		double NonMatchingQuantity = 0;
		double CurrentReferencePrice = 0;
		double FarPrice = 0.0;
		double NearPrice = 0.0;
		uint8_t ImbalanceDirection = 0;
		uint8_t CrossType = 0;
		uint8_t PriceVariationIndicator = 0;
		uint8_t Reserve[61] = {};
	} m_ImbalanceData;

	/*======================================================================*/
	void Clear()
	{
		*this = {};
	}

	/*======================================================================*/
	void Copy(const s_SCBasicSymbolData& Src)
	{
		if (&Src != this)
			*this = Src;
	}
	
	/*======================================================================*/
	bool operator==(const s_SCBasicSymbolData& Right) const
	{
		return DailyNumberOfTrades == Right.DailyNumberOfTrades
			&& LastTradeDateTime == Right.LastTradeDateTime
			&& TickDirection == Right.TickDirection
			&& LastTradeAtSamePrice == Right.LastTradeAtSamePrice
			&& LastTradeAtBidAsk == Right.LastTradeAtBidAsk
			&& OpenInterest == Right.OpenInterest
			&& SharesOutstanding == Right.SharesOutstanding
			&& EarningsPerShare == Right.EarningsPerShare
			&& StrikePrice == Right.StrikePrice
			&& LastBidAskUpdateDateTime == Right.LastBidAskUpdateDateTime
			&& PriceFormat == Right.PriceFormat
			&& ContractSize == Right.ContractSize
			&& BuyRolloverInterest == Right.BuyRolloverInterest
			&& SellRolloverInterest == Right.SellRolloverInterest
			&& TradeIndicator == Right.TradeIndicator
			&& LastTradingDateForFutures == Right.LastTradingDateForFutures
			&& TradingStatus == Right.TradingStatus
			&& TradingDayDate == Right.TradingDayDate
			&& LastMarketDepthUpdateDateTime == Right.LastMarketDepthUpdateDateTime
			&& SettlementPriceDate == Right.SettlementPriceDate
			&& DailyOpenPriceDate == Right.DailyOpenPriceDate
			&& DailyHighPriceDate == Right.DailyHighPriceDate
			&& DailyLowPriceDate == Right.DailyLowPriceDate
			&& DailyVolumeDate == Right.DailyVolumeDate
			&& NumberOfTradesAtCurrentPrice == Right.NumberOfTradesAtCurrentPrice
			&& VolumeValueFormat == Right.VolumeValueFormat
			&& RolloverDate == Right.RolloverDate
			&& m_ImbalanceData.DateTimeUTC == Right.m_ImbalanceData.DateTimeUTC
			&& m_ImbalanceData.MatchingQuantity == Right.m_ImbalanceData.MatchingQuantity
			&& m_ImbalanceData.NonMatchingQuantity == Right.m_ImbalanceData.NonMatchingQuantity
			&& m_ImbalanceData.CurrentReferencePrice == Right.m_ImbalanceData.CurrentReferencePrice
			&& m_ImbalanceData.ImbalanceDirection == Right.m_ImbalanceData.ImbalanceDirection
			&& m_ImbalanceData.CrossType == Right.m_ImbalanceData.CrossType
			&& m_ImbalanceData.FarPrice == Right.m_ImbalanceData.FarPrice
			&& m_ImbalanceData.NearPrice == Right.m_ImbalanceData.NearPrice
			&& m_ImbalanceData.PriceVariationIndicator == Right.m_ImbalanceData.PriceVariationIndicator
			&& DailyBidVolume == Right.DailyBidVolume
			&& DailyAskVolume == Right.DailyAskVolume
			&& DailyOpen == Right.DailyOpen
			&& DailyHigh == Right.DailyHigh
			&& DailyLow == Right.DailyLow
			&& LastTradePrice == Right.LastTradePrice
			&& LastTradeVolume == Right.LastTradeVolume
			&& Bid == Right.Bid
			&& Ask == Right.Ask
			&& AskQuantity == Right.AskQuantity
			&& BidQuantity == Right.BidQuantity
			&& CurrencyValuePerTick == Right.CurrencyValuePerTick
			&& SettlementPrice == Right.SettlementPrice
			&& TickSize == Right.TickSize
			&& AccumulatedLastTradeVolume == Right.AccumulatedLastTradeVolume
			&& DisplayPriceMultiplier == Right.DisplayPriceMultiplier
			&& LowLimitPrice == Right.LowLimitPrice
			&& HighLimitPrice == Right.HighLimitPrice
			&& DailyVolume == Right.DailyVolume;
	}

	/*======================================================================*/
	void MultiplyData(double Multiplier, bool InvertPrices)
	{
		if (Multiplier != 1.0)
		{
			SetAsk(GetAsk() * Multiplier);
			SetBid(GetBid() * Multiplier);
			SetDailyHigh(GetDailyHigh() * Multiplier);
			SetLastTradePrice(GetLastTradePrice() * Multiplier);
			SetDailyLow(GetDailyLow() * Multiplier);
			SetDailyOpen(GetDailyOpen() * Multiplier);
			SetSettlementPrice(GetSettlementPrice() * Multiplier);
		}

		if (InvertPrices)
		{
			SetAsk(SafeInverse(GetAsk()));
			SetBid(SafeInverse(GetBid()));
			SetDailyHigh(SafeInverse(GetDailyHigh()));
			SetLastTradePrice(SafeInverse(GetLastTradePrice()));
			SetDailyLow(SafeInverse(GetDailyLow()));
			SetDailyOpen(SafeInverse(GetDailyOpen()));
			SetSettlementPrice(SafeInverse(GetSettlementPrice()));

		}
	}

	double GetDailyPriceChange() const
	{
		double DailyPriceChange = 0.0;
		if (GetSettlementPrice() != 0.0)
		{
			DailyPriceChange = GetLastTradePrice() - GetSettlementPrice();
		}
		return DailyPriceChange;
	}

	/*======================================================================*/
	double GetDailyOpen() const
	{
		return DailyOpen;
	}
	
	void SetDailyOpen(double Value)
	{
		DailyOpen = Value;
	}

	/*======================================================================*/
	double GetDailyHigh() const
	{
		return DailyHigh;
	}
	
	void SetDailyHigh(double Value)
	{
		DailyHigh = Value;
	}

	/*======================================================================*/
	double GetDailyLow() const
	{
		return DailyLow;
	}
	
	void SetDailyLow(double Value)
	{
		DailyLow = Value;
	}

	/*======================================================================*/
	double GetLastTradePrice() const
	{
		return LastTradePrice;
	}
	
	void SetLastTradePrice(double Value)
	{
		LastTradePrice = Value;
	}

	/*======================================================================*/
	double GetLastTradeVolume() const
	{
		return LastTradeVolume;
	}
	
	void SetLastTradeVolume(double Value)
	{
		LastTradeVolume = Value;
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

	/*======================================================================*/
	double GetAsk() const
	{
		return Ask;
	}
	
	void SetAsk(double Value)
	{
		Ask = Value;
	}

	/*======================================================================*/
	t_MarketDataQuantity GetAskQuantity() const
	{
		return AskQuantity;
	}
	
	void SetAskQuantity(t_MarketDataQuantity Value)
	{
		AskQuantity = Value;
	}

	/*======================================================================*/
	t_MarketDataQuantity GetBidQuantity() const
	{
		return BidQuantity;
	}
	
	void SetBidQuantity(t_MarketDataQuantity Value)
	{
		BidQuantity = Value;
	}

	/*======================================================================*/
	double GetCurrencyValuePerTick() const
	{
		return CurrencyValuePerTick;
	}
	
	void SetCurrencyValuePerTick(double Value)
	{
		CurrencyValuePerTick = Value;
	}

	/*======================================================================*/
	double GetSettlementPrice() const
	{
		return SettlementPrice;
	}
	
	void SetSettlementPrice(double Value)
	{
		SettlementPrice = Value;
	}

	/*======================================================================*/
	double GetTickSize() const
	{
		return TickSize;
	}
	
	void SetTickSize(double Value)
	{
		TickSize = Value;
	}

	/*======================================================================*/
	double GetAccumulatedLastTradeVolume() const
	{
		return AccumulatedLastTradeVolume;
	}
	
	void SetAccumulatedLastTradeVolume(double Value)
	{
		AccumulatedLastTradeVolume = Value;
	}

	/*======================================================================*/
	double GetDisplayPriceMultiplier() const
	{
		return DisplayPriceMultiplier;
	}
	
	void SetDisplayPriceMultiplier(double Value)
	{
		DisplayPriceMultiplier = Value;
	}

	/*======================================================================*/
	double GetLowLimitPrice() const
	{
		return LowLimitPrice;
	}
	
	void SetLowLimitPrice(double Value)
	{
		LowLimitPrice = Value;
	}

	/*======================================================================*/
	double GetHighLimitPrice() const
	{
		return HighLimitPrice;
	}
	
	void SetHighLimitPrice(double Value)
	{
		HighLimitPrice = Value;
	}

	/*======================================================================*/
	double GetDailyVolume() const
	{
		return DailyVolume;
	}
	
	void SetDailyVolume(double Value)
	{
		DailyVolume = Value;
	}

	void AddDailyVolume(double Value)
	{
		DailyVolume += Value;
	}

	/*======================================================================*/
	static double SafeInverse(const double Number)
	{
		if (Number == 0.0)
			return 0.0;

		return (1.0 / Number);
	}

};

#pragma pack(pop)

#endif
