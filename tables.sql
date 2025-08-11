create table books
(
    exchange_ts    DateTime64(6, 'UTC'),
    receive_ts     DateTime64(6, 'UTC'),
    qout_ts        DateTime64(6, 'UTC'),
    exchange       LowCardinality(String),
    inst           LowCardinality(String),

    asks          Array(Tuple(px Float64, qty Float64)),
    bids          Array(Tuple(px Float64, qty Float64)),
    seq_n         Int64,
    mbp           Bool
)
engine = MergeTree PARTITION BY toYYYYMM(receive_ts)
ORDER BY receive_ts
SETTINGS index_granularity = 8192;


CREATE TABLE trades
(
    exchange_ts    DateTime64(6, 'UTC'),
    receive_ts     DateTime64(6, 'UTC'),
    qout_ts        DateTime64(6, 'UTC'),
    exchange       LowCardinality(String),
    inst           LowCardinality(String),

    px            Float64,
    qty           Float64,
    is_buy        Bool,
    is_aggr       Bool,
    seq_n         Int64
)
engine = MergeTree PARTITION BY toYYYYMM(receive_ts)
ORDER BY receive_ts
SETTINGS index_granularity = 8192;


CREATE TABLE launch
(
    orig_ts             DateTime64(6, 'UTC'),
    end_ts              Nullable(DateTime64(6, 'UTC')),
    config              String,
    launch_id           String,
)
ENGINE = MergeTree
PARTITION BY toYYYYMM(orig_ts)
ORDER BY orig_ts
SETTINGS index_granularity = 8192;


CREATE TABLE orders
(
    strategy        Nullable(LowCardinality(String)),
    launch_id       Nullable(String),
    exchange        LowCardinality(String),
    account         Nullable(LowCardinality(String)),
    symbol          LowCardinality(String),
    rec_type        LowCardinality(String),
    status          LowCardinality(String),

    px              Nullable(Decimal64(9)),
    fpx             Decimal64(9),
    qty             Decimal64(9),
    filled          Decimal64(9),

    tif             Nullable(LowCardinality(String)),
    otype           LowCardinality(String),
    is_buy          Bool,

    tag             String,
    trigg_by_tag    Nullable(String),
    oid             Nullable(String),

    base_fee        Decimal64(9),
    quote_fee       Decimal64(9),

    reason          Nullable(LowCardinality(String)),
    role            Nullable(LowCardinality(String)),

    trig_by_exch_ts Nullable(DateTime64(6, 'UTC')),
    trig_by_recv_ts Nullable(DateTime64(6, 'UTC')),
    trig_by_qout_ts Nullable(DateTime64(6, 'UTC')),
    trig_by_seq_n   Nullable(Int64),
    trig_by_exch    Nullable(LowCardinality(String)),

    orig_ts         DateTime64(6, 'UTC'),
    exch_ts         Nullable(DateTime64(6, 'UTC')),
    recv_ts         Nullable(DateTime64(6, 'UTC')),
    qout_ts         Nullable(DateTime64(6, 'UTC')),
    timing          Nullable(String),

    INDEX bf_oid  oid TYPE bloom_filter(0.01) GRANULARITY 64,
    INDEX bf_tag  tag TYPE bloom_filter(0.01) GRANULARITY 64,
    INDEX bf_lid  launch_id TYPE bloom_filter(0.01) GRANULARITY 64
)
ENGINE = MergeTree
PARTITION BY toYYYYMM(orig_ts)
ORDER BY orig_ts
SETTINGS index_granularity = 8192;

CREATE TABLE launch
(
    strategy            LowCardinality(String),
    config              String,
    launch_id           String,
    orig_ts             DateTime64(6, 'UTC'),
    end_ts              Nullable(DateTime64(6, 'UTC'))
)
ENGINE = MergeTree
PARTITION BY toYYYYMM(orig_ts)
ORDER BY orig_ts
SETTINGS index_granularity = 8192;