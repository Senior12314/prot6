# 🛠️ CloudNord Shield Troubleshooting Guide

## XDP Compilation Issues

### Problem: KBUILD_MODNAME errors
```
error: use of undeclared identifier 'KBUILD_MODNAME'
```

**Solution**: The system now includes multiple fallback methods:

1. **Automatic Fallback**: The setup script will automatically use iptables protection if XDP fails
2. **Manual Fallback**: Run `sudo ./src/xdp/iptables_protection.sh` for basic protection
3. **Alternative XDP**: Try the simplified XDP program: `cd src/xdp && make clean && make`

### Problem: Kernel headers not found
```
fatal error: 'linux/bpf.h' file not found
```

**Solution**:
```bash
# Install kernel headers
sudo apt update
sudo apt install linux-headers-$(uname -r)

# Reinstall build tools
sudo apt install build-essential clang llvm libbpf-dev
```

### Problem: eBPF compilation fails
```
clang: error: unsupported option '-target bpf'
```

**Solution**:
```bash
# Install newer clang
sudo apt install clang-14 llvm-14

# Use alternative compiler
export CC=clang-14
cd src/xdp && make clean && make
```

## Alternative Protection Methods

### Method 1: iptables Protection (Recommended Fallback)
```bash
# Run the iptables protection script
sudo ./src/xdp/iptables_protection.sh
```

### Method 2: Basic Firewall Rules
```bash
# Allow established connections
sudo iptables -A INPUT -m state --state ESTABLISHED,RELATED -j ACCEPT

# Rate limit Minecraft connections
sudo iptables -A INPUT -p tcp --dport 25565 -m conntrack --ctstate NEW -m recent --set --name minecraft
sudo iptables -A INPUT -p tcp --dport 25565 -m conntrack --ctstate NEW -m recent --update --seconds 60 --hitcount 10 --name minecraft -j DROP

# Allow proxy ports
for port in {30000..30100}; do
    sudo iptables -A INPUT -p tcp --dport $port -j ACCEPT
done
```

### Method 3: Disable XDP Protection
If XDP continues to fail, you can run CloudNord Shield without kernel-level protection:

```bash
# Start without XDP
./start.sh

# The system will automatically use application-level protection
```

## Common Issues and Solutions

### Issue: "Permission denied" errors
**Solution**: Ensure you're running as root for XDP operations:
```bash
sudo ./start.sh
```

### Issue: Port already in use
**Solution**: Check what's using the port and kill the process:
```bash
# Check port usage
sudo netstat -tlnp | grep :8080

# Kill the process
sudo kill -9 <PID>
```

### Issue: Database connection errors
**Solution**: Reinitialize the database:
```bash
# Remove old database
rm data/cloudnord.db

# Reinitialize
node src/database/init.js
```

### Issue: PM2 processes not starting
**Solution**: Check PM2 status and restart:
```bash
# Check PM2 status
pm2 status

# Restart all processes
pm2 restart all

# View logs
pm2 logs
```

### Issue: Web panel not accessible
**Solution**: Check firewall and port configuration:
```bash
# Check if port 8080 is open
sudo ufw status

# Allow port 8080
sudo ufw allow 8080

# Check if service is running
pm2 status
```

## Performance Optimization

### For Systems with Limited Resources
```bash
# Reduce connection limits in config.json
{
  "xdp": {
    "max_connections_per_ip": 5
  }
}
```

### For High-Traffic Servers
```bash
# Increase limits in config.json
{
  "xdp": {
    "max_connections_per_ip": 50
  }
}
```

## Debugging Commands

### Check System Status
```bash
# Run the status script
./status.sh

# Check PM2 processes
pm2 status

# View logs
pm2 logs cloudnord-panel
pm2 logs cloudnord-proxy
```

### Check Network Configuration
```bash
# Check XDP program status
ip link show dev eth0

# Check iptables rules
sudo iptables -L -n

# Check network connections
netstat -tlnp
```

### Check Database
```bash
# Check database file
ls -la data/cloudnord.db

# Query database
sqlite3 data/cloudnord.db "SELECT * FROM servers;"
```

## Getting Help

If you continue to experience issues:

1. **Check the logs**: `pm2 logs`
2. **Run status check**: `./status.sh`
3. **Verify system requirements**: Ubuntu 22.04+, 2GB+ RAM
4. **Check kernel version**: `uname -r`
5. **Verify network interface**: `ip link show`

## Alternative Installation Methods

### Docker Installation (Coming Soon)
```bash
# Docker-based installation will be available soon
docker run -d --name cloudnord-shield \
  -p 8080:8080 \
  -p 30000-30100:30000-30100 \
  cloudnord/shield
```

### Manual Compilation
```bash
# Compile XDP manually
cd src/xdp
clang -O2 -target bpf -c cloudnord_xdp_simple.c -o cloudnord_xdp.o
```

---

**🛡️ CloudNord Shield will work with or without XDP - the system automatically falls back to iptables protection!**
