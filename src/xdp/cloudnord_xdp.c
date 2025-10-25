#include <linux/bpf.h>
#include <bpf/bpf_helpers.h>
#include <bpf/bpf_endian.h>

// Simple XDP program for basic packet filtering
SEC("xdp")
int cloudnord_xdp_filter(struct xdp_md *ctx) {
    // Basic packet validation
    void *data_end = (void *)(long)ctx->data_end;
    void *data = (void *)(long)ctx->data;
    
    // Simple length check
    if (data + 14 > data_end) {
        return XDP_DROP;
    }
    
    // Allow all packets for now (basic protection)
    return XDP_PASS;
}

char _license[] SEC("license") = "GPL";