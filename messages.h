#ifndef MESSAGES_H
#define MESSAGES_H

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

enum class AeronOrderType : uint8_t {
  LIMIT,
  MARKET,
  CANCEL,
  AMMEND,
  BATCH,
  UNKNOWN
};

inline AeronOrderType string_to_aeron_order_type(const std::string &text) {
  if (text == "limit")
    return AeronOrderType::LIMIT;
  if (text == "market")
    return AeronOrderType::MARKET;
  if (text == "cancel")
    return AeronOrderType::CANCEL;
  if (text == "ammend")
    return AeronOrderType::AMMEND;
  if (text == "batch")
    return AeronOrderType::BATCH;
  return AeronOrderType::UNKNOWN;
}

enum class AeronOrderState : uint8_t {
  exec_entered,
  balance_rejected,
  rate_limits_rejected,
  exec_accepted,
  exchange_accepted,
  in_order_book,
  pending_cancel,
  pending_execution,
  filled,
  partially_filled,
  partially_filled_pending_cancel,
  partially_filled_rejected_cancel,
  rejected_cancel,
  rejected_place,
  rejected,
  canceled
};

enum class AeronTimeInForce : uint8_t { GTC, POST, FOK, IOC, EMPTY };

inline AeronTimeInForce string_to_aeron_tif(const std::string &text) {
  if (text == "GTC" || text == "gtc")
    return AeronTimeInForce::GTC;
  if (text == "POST" || text == "post" || text == "PostOnly")
    return AeronTimeInForce::POST;
  if (text == "FOK" || text == "fok")
    return AeronTimeInForce::FOK;
  if (text == "IOC" || text == "ioc")
    return AeronTimeInForce::IOC;
  return AeronTimeInForce::EMPTY;
}

enum class AeronStpMode : uint8_t { CM, CT, CB, EMPTY };

inline AeronStpMode string_to_aeron_stp_mode(const std::string &text) {
  if (text == "CM")
    return AeronStpMode::CM;
  if (text == "CT")
    return AeronStpMode::CT;
  if (text == "CB")
    return AeronStpMode::CB;
  return AeronStpMode::EMPTY;
}

enum class AeronRole : uint8_t { taker, maker, empty };

inline AeronRole string_to_aeron_role(const std::string &text) {
  if (text == "taker")
    return AeronRole::taker;
  if (text == "maker")
    return AeronRole::maker;
  return AeronRole::empty;
}

enum class AeronMessageType : uint8_t {
  EXECUTION_UPDATE,
  ORDER_UPDATE,
  BALANCE_UPDATE,
  POSITION_UPDATE,
  INSTRUMENT_INFO,
  EXEC_REQUEST,
  STRATEGY_ORDER,
  STRATEGY_ORDERS_BATCH,
  ORDER_BOOK_BBA,
  ORDER_BOOK_SNAPSHOT,
  ORDER_BOOK_INCREMENTAL,
  TRADES,
  UNKNOWN
};

inline std::string message_type_to_string(const AeronMessageType type) {
  switch (type) {
  case AeronMessageType::EXECUTION_UPDATE:
    return "execution_update";
  case AeronMessageType::ORDER_UPDATE:
    return "order_update";
  case AeronMessageType::BALANCE_UPDATE:
    return "balance_update";
  case AeronMessageType::POSITION_UPDATE:
    return "position_update";
  case AeronMessageType::INSTRUMENT_INFO:
    return "instrument_info";
  case AeronMessageType::EXEC_REQUEST:
    return "exec_request";
  case AeronMessageType::STRATEGY_ORDER:
    return "strategy_order";
  case AeronMessageType::STRATEGY_ORDERS_BATCH:
    return "strategy_orders_batch";
  case AeronMessageType::ORDER_BOOK_BBA:
    return "order_book_bba";
  case AeronMessageType::ORDER_BOOK_SNAPSHOT:
    return "order_book_snapshot";
  case AeronMessageType::ORDER_BOOK_INCREMENTAL:
    return "order_book_incremental";
  case AeronMessageType::TRADES:
    return "trades";
  default:
    return "unknown";
  }
}

template <typename Derived> struct MessageBase {
  AeronMessageType message_type = AeronMessageType::UNKNOWN;
  int64_t recv_ts = 0;
  int64_t q_in_ns = 0;
  int64_t q_out_ns = 0;
};

struct AeronExecutionUpdate : MessageBase<AeronExecutionUpdate> {
  char inst[16] = {};
  AeronOrderType otype = AeronOrderType::UNKNOWN;
  double px = 0;
  double qty = 0;
  bool is_buy = false;
  double base_fee = 0;
  double quote_fee = 0;
  char tag[48] = {};
  char oid[48] = {};
  AeronRole role = AeronRole::empty;
  int64_t exch_ts = 0;
};

struct AeronOrderUpdate : MessageBase<AeronOrderUpdate> {
  char inst[16] = {};
  char tag[48] = {};
  AeronOrderType otype = AeronOrderType::UNKNOWN;
  AeronOrderState status = AeronOrderState::exec_entered;
  double qty = 0;
  bool is_buy = false;
  double filled = 0;
  double px = 0;
  char oid[48] = {};
  double fpx = 0;
  AeronTimeInForce tif = AeronTimeInForce::GTC;
  int64_t exch_ts = 0;
};

struct AeronBalanceUpdate : MessageBase<AeronBalanceUpdate> {
  char currency[16] = {};
  double available = 0;
  double locked = 0;
  double margin = 0;
};

struct AeronPositionUpdate : MessageBase<AeronPositionUpdate> {
  char inst[16] = {};
  bool is_long = false;
  double qty = 0;
  double unrealized_pnl = 0;
  double entry_price_avg = 0;
  char currency[16] = {};
  char margin_currency[16] = {};
};

struct AeronInstrumentInfo : MessageBase<AeronInstrumentInfo> {
  char exchange[16] = {};
  char category[16] = {};
  char symbol[16] = {};
  char inst[16] = {};
  char base[8] = {};
  char quote[8] = {};
  double min_ord_qty_sz = 0;
  double min_ord_cash_sz = 0;
  int32_t px_prec = 0;
  int32_t qty_prec = 0;
  int32_t cash_prec = 0;
  double taker_fee = 0;
  double maker_fee = 0;
  int32_t min_leverage = 0;
  int32_t max_leverage = 0;
  double contract_size = 0;
};

static constexpr size_t AeronExecRequestMaxSymbols = 16;

struct AeronExecRequest : MessageBase<AeronExecRequest> {
  char method[16] = {};
  size_t n_symbols = 0;
  char symbols[][AeronExecRequestMaxSymbols];
};

template <size_t N>
struct AeronExecRequestFixed : MessageBase<AeronExecRequestFixed<N>> {
  char method[16] = {};
  size_t n_symbols = 0;
  char symbols[N][AeronExecRequestMaxSymbols];
};

struct AeronStrategyOrder : MessageBase<AeronStrategyOrder> {
  char inst[16] = {};
  AeronOrderType otype = AeronOrderType::UNKNOWN;
  bool is_buy = false;
  double px = 0;
  double qty = 0;
  AeronTimeInForce tif = AeronTimeInForce::GTC;
  AeronStpMode stp_mode = AeronStpMode::EMPTY;
  char tag[48] = {};
  char triggered_by[48] = {};
  int64_t orig_ts = 0;
  int64_t qin_ts = 0;
  int64_t qout_ts = 0;
  int64_t leverage = 0;
  bool allow_batch = false;
};

struct AeronStrategyOrdersBatch : MessageBase<AeronStrategyOrdersBatch> {
  size_t n_orders = 0;
  AeronStrategyOrder orders[];
};

template <size_t N>
struct AeronStrategyOrdersBatchFixed
    : MessageBase<AeronStrategyOrdersBatchFixed<N>> {
  size_t n_orders = 0;
  AeronStrategyOrder orders[N];
};

struct AeronOrderBookEntry {
  double px = 0;
  double qty = 0;
};

struct AeronOrderBookSnapshotDynamicSize
    : MessageBase<AeronOrderBookSnapshotDynamicSize> {
  size_t asks_n = 0;
  size_t bids_n = 0;
  size_t seq_n = 0;
  char inst[16] = {};
  int64_t exch_ts = 0;
  AeronOrderBookEntry entries[];
};

template <size_t N>
struct AeronOrderBookSnapshotFixedSize
    : MessageBase<AeronOrderBookSnapshotFixedSize<N>> {
  size_t asks_n = 0;
  size_t bids_n = 0;
  size_t seq_n = 0;
  char inst[16] = {};
  int64_t exch_ts = 0;
  AeronOrderBookEntry entries[N];
};

struct AeronOrderBookBBA : MessageBase<AeronOrderBookBBA> { // Best Bid and Ask
  size_t asks_n = 1;
  size_t bids_n = 1;
  size_t seq_n = 0;
  int64_t exch_ts = 0;
  char inst[16] = {};
  AeronOrderBookEntry entries[2];
};

struct AeronOrderBookIncrementalUpdate
    : MessageBase<AeronOrderBookIncrementalUpdate> {
  size_t asks_n = 0;
  size_t bids_n = 0;
  size_t seq_n = 0;
  char inst[16] = {};
  int64_t exch_ts = 0;
  AeronOrderBookEntry entries[];
};

struct AeronTrade {
  bool is_buy = false;
  double px = 0;
  double qty = 0;
  char inst[16] = {};
};

struct AeronTradesUpdate : MessageBase<AeronTradesUpdate> {
  size_t n_trades = 0;
  int64_t exch_ts = 0;
  AeronTrade trades[];
};

#endif // MESSAGES_H
