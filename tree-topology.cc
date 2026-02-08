#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/internet-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/netanim-module.h"

using namespace ns3;

int main()
{
    NodeContainer nodes;
    nodes.Create(15);

    PointToPointHelper p2p;
    p2p.SetDeviceAttribute("DataRate", StringValue("5Mbps"));
    p2p.SetChannelAttribute("Delay", StringValue("2ms"));

    std::vector<NetDeviceContainer> links;

    for(int i=1;i<15;i++)
    {
        int parent=(i-1)/2;
        NodeContainer pair(nodes.Get(parent),nodes.Get(i));
        links.push_back(p2p.Install(pair));
    }

    InternetStackHelper stack;
    stack.Install(nodes);

    Ipv4AddressHelper address;

    for(uint32_t i=0;i<links.size();i++)
    {
        std::ostringstream subnet;
        subnet<<"10.1."<<i+1<<".0";
        address.SetBase(subnet.str().c_str(),"255.255.255.0");
        address.Assign(links[i]);
    }

    AnimationInterface anim("tree.xml");

    Simulator::Stop(Seconds(5));
    Simulator::Run();
    Simulator::Destroy();

    return 0;
}
