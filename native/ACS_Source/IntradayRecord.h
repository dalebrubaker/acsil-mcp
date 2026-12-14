#ifndef INTRADAY_RECORD_H
#define INTRADAY_RECORD_H

#include "ACSILTypes.h"

/********************************************************************/
// s_IntradayRecord

//Special values used for s_IntradayRecord::Open
const float SINGLE_TRADE_WITH_BID_ASK = 0.0F;
const float FIRST_SUB_TRADE_OF_UNBUNDLED_TRADE_VALUE = -1.99900095e+37F;
const float LAST_SUB_TRADE_OF_UNBUNDLED_TRADE_VALUE = -1.99900197e+37F;

const float OPEN_VALUE_ODD_LOT_TRADE = -1.99900285e+37F;
const float OPEN_VALUE_FINRA_ALTERNATIVE_DISPLAY_FACILITY_TRADE = -1.99900298e+37F;

struct s_IntradayRecord
{
	//--- Members ----------------------------------------------------

	SCDateTimeMS DateTime;

	float Open = 0.0f;
	float High = 0.0f;
	float Low = 0.0f;
	float Close = 0.0f;

	uint32_t NumTrades = 0;
	uint32_t TotalVolume = 0;
	uint32_t BidVolume = 0;
	uint32_t AskVolume = 0;

	//--- Methods ----------------------------------------------------

	bool operator==(const s_IntradayRecord& Right) const;

	s_IntradayRecord& operator += (const float Amount);
	s_IntradayRecord& operator *= (const double Multiplier);
	s_IntradayRecord& operator /= (const float Divisor);

	void AddAdjustment
		( const float Amount
		, const bool AdjustZeroValues
		);

	bool IsEmpty() const;

	void Clear();
	void ClearOpenFlags();

	void Fix();

	bool IsSingleTradeWithBidAsk() const;
	bool IsFirstSubTradeOfUnbundledTrade() const;
	bool IsLastSubTradeOfUnbundledTrade() const;
	bool IsFirstOrLastSubTradeOfUnbundledTrade() const;
	bool IsBidAskUpdateOnly() const;

	double GetOpen() const;
	double GetHigh() const;
	double GetLow() const;
	double GetClose() const;
	double GetBidPrice() const;
	double GetAskPrice() const;

	void SetOpen(double NewValue);
	void SetHigh(double NewValue);
	void SetLow(double NewValue);
	void SetClose(double NewValue);

	void SetTotalVolume(double NewValue);
	void SetBidVolume(double NewValue);
	void SetAskVolume(double NewValue);
};

/********************************************************************/
// s_Header

struct s_IntradayFileHeader
{
	static const uint32_t UNIQUE_HEADER_ID = 0x44494353;  // "SCID"

	uint32_t FileTypeUniqueHeaderID = UNIQUE_HEADER_ID;  // "SCID"
	uint32_t HeaderSize = sizeof(s_IntradayFileHeader);

	uint32_t RecordSize = sizeof(s_IntradayRecord);
	uint16_t Version = 1;

	uint16_t Unused1 = 0;

	uint32_t Unused2 = 0;

	char Reserve[36] = {};
};

/****************************************************************************/
// s_IntradayRecord

/*==========================================================================*/
inline bool s_IntradayRecord::operator==(const s_IntradayRecord& Right) const
{
	return DateTime == Right.DateTime
		&& Open == Right.Open
		&& High == Right.High
		&& Low == Right.Low
		&& Close == Right.Close
		&& NumTrades == Right.NumTrades
		&& TotalVolume == Right.TotalVolume
		&& BidVolume == Right.BidVolume
		&& AskVolume == Right.AskVolume;
}

/*==========================================================================*/
inline s_IntradayRecord&
s_IntradayRecord::operator += (const float Amount)
{
	if (!IsSingleTradeWithBidAsk())
		Open += Amount;

	High += Amount;
	Low += Amount;
	Close += Amount;

	return *this;
}

/*==========================================================================*/
inline s_IntradayRecord&
s_IntradayRecord::operator *= (const double Multiplier)
{
	if (!IsSingleTradeWithBidAsk())
		Open *= static_cast<float>(Multiplier);

	High *= static_cast<float>(Multiplier);
	Low *= static_cast<float>(Multiplier);
	Close *= static_cast<float>(Multiplier);

	return *this;
}

/*==========================================================================*/
inline s_IntradayRecord&
s_IntradayRecord::operator /= (const float Divisor)
{
	if (!IsSingleTradeWithBidAsk())
		Open /= Divisor;

	High /= Divisor;
	Low /= Divisor;
	Close /= Divisor;

	return *this;
}
/*============================================================================
Adds the given Amount to the prices, so long as the prices are non-zero,
or AdjustZeroValues is true.
----------------------------------------------------------------------------*/
inline void s_IntradayRecord::AddAdjustment
(const float Amount
	, const bool AdjustZeroValues
)
{
	if (!IsSingleTradeWithBidAsk())
	{
		if (Open != 0.0f || AdjustZeroValues)
			Open += Amount;
	}

	if (High != 0.0f || AdjustZeroValues)
		High += Amount;

	if (Low != 0.0f || AdjustZeroValues)
		Low += Amount;

	if (Close != 0.0f || AdjustZeroValues)
		Close += Amount;
}

/*==========================================================================*/
inline bool s_IntradayRecord::IsEmpty() const
{
	return DateTime.IsUnset()
		&& Open == 0.0f
		&& High == 0.0f
		&& Low == 0.0f
		&& Close == 0.0f
		&& NumTrades == 0
		&& TotalVolume == 0;
}

/*==========================================================================*/
inline void s_IntradayRecord::Clear()
{
	*this = {};
}

/*==========================================================================*/
inline void s_IntradayRecord::ClearOpenFlags()
{
	Open = 0.0f;
}

/*============================================================================
This function fixes any data that looks erroneous.
----------------------------------------------------------------------------*/
inline void s_IntradayRecord::Fix()
{
	if (NumTrades > INT_MAX)
		NumTrades = 0;

	if (TotalVolume > INT_MAX)
		TotalVolume = 0;

	if (BidVolume > INT_MAX)
		BidVolume = 0;

	if (AskVolume > INT_MAX)
		AskVolume = 0;
}

/*==========================================================================*/
inline bool s_IntradayRecord::IsSingleTradeWithBidAsk() const
{
	return NumTrades == 1
		&& (Open == 0.0
			|| Open == FIRST_SUB_TRADE_OF_UNBUNDLED_TRADE_VALUE
			|| Open == LAST_SUB_TRADE_OF_UNBUNDLED_TRADE_VALUE
			);
}

/*==========================================================================*/
inline bool s_IntradayRecord::IsFirstSubTradeOfUnbundledTrade() const
{
	return (Open == FIRST_SUB_TRADE_OF_UNBUNDLED_TRADE_VALUE);
}

/*==========================================================================*/
inline bool s_IntradayRecord::IsLastSubTradeOfUnbundledTrade() const
{
	return (Open == LAST_SUB_TRADE_OF_UNBUNDLED_TRADE_VALUE);
}

/*==========================================================================*/
inline bool s_IntradayRecord::IsFirstOrLastSubTradeOfUnbundledTrade() const
{
	return Open == FIRST_SUB_TRADE_OF_UNBUNDLED_TRADE_VALUE
		|| Open == LAST_SUB_TRADE_OF_UNBUNDLED_TRADE_VALUE;
}

/*==========================================================================*/
inline bool s_IntradayRecord::IsBidAskUpdateOnly() const
{
	return NumTrades == 1
		&& TotalVolume == 0
		&& Open == 0.0
		&& High != 0.0
		&& Low != 0.0;
}

/*==========================================================================*/
inline double s_IntradayRecord::GetOpen() const
{
	if (IsSingleTradeWithBidAsk())
		return Close;

	return Open;
}

/*==========================================================================*/
inline double s_IntradayRecord::GetHigh() const
{
	if (IsSingleTradeWithBidAsk())
		return Close;

	return High;
}

/*==========================================================================*/
inline double s_IntradayRecord::GetLow() const
{
	if (IsSingleTradeWithBidAsk())
		return Close;

	return Low;
}

/*==========================================================================*/
inline double s_IntradayRecord::GetClose() const
{
	return Close;
}

/*==========================================================================*/
inline double s_IntradayRecord::GetBidPrice() const
{
	if (!IsSingleTradeWithBidAsk())
		return 0.0f;

	return Low;
}

/*==========================================================================*/
inline double s_IntradayRecord::GetAskPrice() const
{
	if (!IsSingleTradeWithBidAsk())
		return 0.0f;

	return High;
}

/*==========================================================================*/
inline void s_IntradayRecord::SetOpen(double NewValue)
{
	Open = static_cast<float>(NewValue);
}

/*==========================================================================*/
inline void s_IntradayRecord::SetHigh(double NewValue)
{
	High = static_cast<float>(NewValue);
}

/*==========================================================================*/
inline void s_IntradayRecord::SetLow(double NewValue)
{
	Low = static_cast<float>(NewValue);
}

/*==========================================================================*/
inline void s_IntradayRecord::SetClose(double NewValue)
{
	Close = static_cast<float>(NewValue);
}

/*==========================================================================*/
inline void s_IntradayRecord::SetTotalVolume(double NewValue)
{
	TotalVolume = static_cast<uint32_t>(NewValue);
}

/*==========================================================================*/
inline void s_IntradayRecord::SetBidVolume(double NewValue)
{
	BidVolume = static_cast<uint32_t>(NewValue);
}

/*==========================================================================*/
inline void s_IntradayRecord::SetAskVolume(double NewValue)
{
	AskVolume = static_cast<uint32_t>(NewValue);
}

#endif
