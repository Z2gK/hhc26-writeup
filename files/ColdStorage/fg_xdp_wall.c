#include <linux/bpf.h>
#include <bpf/bpf_helpers.h>

struct {
    __uint(type, BPF_MAP_TYPE_ARRAY);
    __uint(max_entries, 8);
    __type(key, __u32);
    __type(value, __u64);
} fg_status SEC(".maps");

SEC("xdp")
int fg_xdp_wall(struct xdp_md *ctx)
{
    void *data_end = (void *)(long)ctx->data_end;
    void *data = (void *)(long)ctx->data;
    unsigned char suffix[5] = {};
    __u64 len = data_end - data;
    int action = XDP_PASS; // r6 = 2

    if (len < 4)
        return XDP_PASS;

    // Check if the last 4 bytes of the packet are "FROS" (0x46, 0x52, 0x4f, 0x53)
    if (bpf_xdp_load_bytes(ctx, (__u32)(len - 4), suffix, 4) == 0 &&
        suffix[0] == 'F' &&
        suffix[1] == 'R' &&
        suffix[2] == 'O' &&
        suffix[3] == 'S') {

        action = XDP_ABORTED; // r6 = 0
        __u32 key = XDP_ABORTED;
        __u64 *value = bpf_map_lookup_elem(&fg_status, &key);
        if (value)
            __sync_fetch_and_add(value, 1);

        return action;
    }

    // Check if the last 5 bytes of the packet are "FROST" (0x46, 0x52, 0x4f, 0x53, 0x54)
    if (len >= 5 &&
        bpf_xdp_load_bytes(ctx, (__u32)(len - 5), suffix, 5) == 0 &&
        suffix[0] == 'F' &&
        suffix[1] == 'R' &&
        suffix[2] == 'O' &&
        suffix[3] == 'S' &&
        suffix[4] == 'T') {

        action = XDP_DROP; // r6 = 1
        __u32 key = XDP_DROP;
        __u64 *value = bpf_map_lookup_elem(&fg_status, &key);
        if (value)
            __sync_fetch_and_add(value, 1);
    }

    return action;
}
