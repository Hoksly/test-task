template <typename ConvertPolicy, typename BatchPolicy>
class ClickHouseConnector {

public:
  void init() {} // Initialize the connector, e.g., set up connection parameters

  // Must support all messages defined in messages.h
  template <typename MessageType> void submit(const MessageType &message) {
    batch_policy_(message);
  }

  void flush(); // Flush all messages collected. Intended to be used by policies
                // and inside destructor

protected:
  BatchPolicy batch_policy_;
  ConvertPolicy convert_policy_;

  friend BatchPolicy;
  friend ConvertPolicy;
};

struct ClickHouseConnectorBatchPolicy {
  template <typename MessageType> void operator()(const MessageType &message) {
    // Logic to handle batching of messages
  }
};

struct ClickHouseConnectorConvertPolicy {};