#pragma once

#ifdef __cplusplus
extern "C" {
#endif
    
#include "types.h"

typedef enum {
    IP_VER4 = 4,
    IP_VER6 = 6
} ip_version_t;

typedef struct __attribute__((aligned(8))) net_l4_endpoint {
    ip_version_t ver;
    uint8_t ip[16];
    uint16_t port;
} net_l4_endpoint;

typedef enum {
    PROTO_NONE = 0,
    PROTO_ICMP = 1,
    PROTO_IGMP = 2,
    PROTO_TCP = 6,
    PROTO_UDP = 17,
    PROTO_ICMPV6 = 58
} protocol_t;

typedef enum {
    L4_INPUT_DROP = 0,
    L4_INPUT_HANDLED,
    L4_INPUT_NO_LISTENER
} l4_input_result_t;

typedef uint64_t socket_handle_t;
typedef uint16_t l3_id_t;

typedef enum {
    IP_TX_AUTO = 0,
    IP_TX_BOUND_L2 = 1,
    IP_TX_BOUND_L3 = 2
} ip_tx_scope_t;

typedef struct {
    union {
        uint8_t ifindex;
        l3_id_t l3_id;
    } target;
    ip_tx_scope_t scope;
    uint8_t multicast_hops;
    bool has_multicast_hops;
    bool multicast_loop;
    bool has_multicast_loop;
    uint32_t l3_generation;
} ip_tx_opts_t;

#ifdef __cplusplus
}
#endif