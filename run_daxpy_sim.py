import m5
from m5.objects import *
import argparse

parser = argparse.ArgumentParser()
parser.add_argument("--num_cpus", type=int, default=1)
parser.add_argument("--op_lat", type=int, default=3)
parser.add_argument("--issue_lat", type=int, default=4)
parser.add_argument("--binary", type=str, default="./daxpy_part")
parser.add_argument("--vec_size", type=int, default=1024)
args = parser.parse_args()

assert args.op_lat + args.issue_lat == 7

system = System()
system.clk_domain = SrcClockDomain(clock="1GHz", voltage_domain=VoltageDomain())
system.mem_mode = "timing"
system.mem_ranges = [AddrRange("512MB")]
system.membus = SystemXBar()

system.cpu = [TimingSimpleCPU(cpu_id=i) for i in range(args.num_cpus)]

for cpu in system.cpu:
    cpu.clk_domain = system.clk_domain
    cpu.icache_port = system.membus.cpu_side_ports
    cpu.dcache_port = system.membus.cpu_side_ports
    cpu.createInterruptController()
    cpu.interrupts[0].pio = system.membus.mem_side_ports
    cpu.interrupts[0].int_requestor = system.membus.cpu_side_ports
    cpu.interrupts[0].int_responder = system.membus.mem_side_ports

system.mem_ctrl = MemCtrl()
system.mem_ctrl.dram = DDR3_1600_8x8()
system.mem_ctrl.dram.range = system.mem_ranges[0]
system.mem_ctrl.port = system.membus.mem_side_ports
system.system_port = system.membus.cpu_side_ports

chunk = args.vec_size // args.num_cpus
for i, cpu in enumerate(system.cpu):
    start = i * chunk
    end = start + chunk if i < args.num_cpus - 1 else args.vec_size
    process = Process(pid=100 + i)
    process.cmd = [args.binary, str(args.vec_size), str(start), str(end)]
    cpu.workload = process
    cpu.createThreads()

system.workload = SEWorkload.init_compatible(args.binary)

root = Root(full_system=False, system=system)
m5.instantiate()

print(f"Simulating: {args.num_cpus} cores, opLat={args.op_lat}, issueLat={args.issue_lat}")
exit_event = m5.simulate()
print(f"Done @ tick {m5.curTick()} : {exit_event.getCause()}")
