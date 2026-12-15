import json
import tempfile
import unittest
from copy import deepcopy
from pathlib import Path
from archsearch.architecture.model import Architecture
from archsearch.components.models import Storage
from archsearch.workload import Program
from archsearch.generator.build import generate
from archsearch.architecture.instance import ArchitectureInstance


def config():
    bw = dict(read=1024e6, write=1024e6, shared=True, total=1024e6)
    stores = [dict(id=id, type='memory' if id=='llc' else 'buffer', capacity_bytes=16384, bandwidth=bw)
              for id in ('llc','core0','core1','hbm')]
    links = [dict(id='to_'+id, type='interconnect', src='llc', dst=id, bandwidth=bw, latency_seconds=1e-6)
             for id in ('core0','core1','hbm')]
    stores[0]['ports'] = {'cores':dict(bandwidth=1024e6, policy='dynamic', links=['to_core0','to_core1'])}
    return dict(schema='archsearch.architecture.v1', id='ports',components=stores+links,compute_access={})


def run(raw):
    p=Program('transfers')
    source=p.role('source',Storage,kind='memory')
    data=p.tensor('x',(256,),'fp32',source,initialized=True)
    roles={'source':'llc'};routes={}
    for id in ('core0','core1'):
        role=p.role(id,Storage,kind='buffer');target=p.tensor(id,(256,),'fp32',role)
        route=p.route(id,source,role,access='read');p.copy(data,target,route=route,stream=id)
        roles[id]=id;routes[id]=['to_'+id]
    return p.compile(Architecture.from_dict(raw),dict(roles=roles,routes=routes)).run()


class BandwidthPortTests(unittest.TestCase):
    def test_shared_budget_and_input_unchanged(self):
        raw=config();before=deepcopy(raw);result=run(raw)
        self.assertEqual(raw,before)
        self.assertAlmostEqual(result['seconds'],3e-6)
        self.assertEqual(result['resources']['shared_link:llc:cores:shared']['bytes'],2048)
        raw['components'][0]['ports']['cores']['bandwidth']*=2
        self.assertAlmostEqual(run(raw)['seconds'],2e-6)

    def test_unused_port_does_not_change_timing(self):
        raw=config();del raw['components'][0]['ports'];before=run(raw)
        raw['components'][0]['ports']={'hbm':dict(bandwidth=1,policy='static',links=['to_hbm'])}
        after=run(raw)
        self.assertEqual(before['seconds'],after['seconds'])
        self.assertEqual(before['trace'],after['trace'])

    def test_source_and_destination_limits_both_apply(self):
        raw=config();raw['components'][1]['ports']={'input':dict(bandwidth=512e6,policy='dynamic',links=['to_core0'])}
        self.assertAlmostEqual(run(raw)['seconds'],3e-6)

    def test_static_and_token_policies(self):
        raw=config();port=raw['components'][0]['ports']['cores'];port['policy']='static'
        self.assertAlmostEqual(run(raw)['seconds'],3e-6)
        port['policy']='token_bucket';port['parameters']={'burst_bytes':1024,'initial_tokens_bytes':0}
        self.assertGreaterEqual(run(raw)['seconds'],3e-6)

    def test_invalid_membership_and_policy_rejected(self):
        changes=[lambda p:p.update(bandwidth=0),lambda p:p.update(policy='unknown'),
                 lambda p:p.update(links=['missing']),lambda p:p.update(links=['to_core0','to_core0']),
                 lambda p:p.update(parameters={'kind':'static'}),lambda p:p.update(parameters={'units':{}})]
        for change in changes:
            raw=config();change(raw['components'][0]['ports']['cores'])
            with self.assertRaises(ValueError):Architecture.from_dict(raw)
        raw=config();raw['components'][0]['ports']['other']=deepcopy(raw['components'][0]['ports']['cores'])
        with self.assertRaisesRegex(ValueError,'multiple bandwidth ports'):Architecture.from_dict(raw)
        raw=config();raw['components'][2]['ports']=raw['components'][0].pop('ports')
        with self.assertRaisesRegex(ValueError,'does not touch'):Architecture.from_dict(raw)

    def test_generation_preserves_user_port_configuration(self):
        raw=config()
        with tempfile.TemporaryDirectory() as temp:
            source=Path(temp)/'source.json';source.write_text(json.dumps(raw))
            output=generate(source,Path(temp)/'instance')
            saved=json.loads((output/'architecture.json').read_text())
            self.assertEqual(saved['components'][0]['ports'],raw['components'][0]['ports'])
            instance=ArchitectureInstance.load(output)
            self.assertIsNotNone(instance)

    def test_template_links_qualified(self):
        from archsearch.archdsl import compile_architecture
        raw=config()
        templates={c['id']:{k:v for k,v in c.items() if k!='id'} for c in raw['components']}
        templates['group']=dict(type='group',instances=[dict(id=c['id'],template=c['id']) for c in raw['components']],ports={},compute_access={})
        d=dict(schema='archsearch.archdsl.v1',id='nested',templates=templates,instances=[dict(id='ce',template='group')],compute_access={})
        expanded,a=compile_architecture(d)
        self.assertEqual(a.bandwidth_ports['ce.llc:cores'].links,('ce.to_core0','ce.to_core1'))

        for scope in (d, templates['group']):
            scope['shared_bandwidth'] = []
            with self.assertRaisesRegex(ValueError, 'shared_bandwidth'):
                compile_architecture(d)
            del scope['shared_bandwidth']
        with self.assertRaisesRegex(ValueError, 'shared_bandwidth'):
            Architecture.from_dict(dict(expanded, shared_bandwidth=[]))

    def test_per_request_rejects_parameters(self):
        raw = config()
        port = raw['components'][0]['ports']['cores']
        port['policy'] = 'per_request'
        port['parameters'] = {'units': {'to_core0': 'a', 'to_core1': 'b'}}
        with self.assertRaisesRegex(ValueError, 'per_request'):
            Architecture.from_dict(raw)

    def test_parent_port_reference_cannot_escape_root(self):
        from archsearch.archdsl import compile_architecture
        doc = dict(schema='archsearch.archdsl.v1', id='invalid', compute_access={},
                   templates={'store': dict(type='buffer', ports={'x': dict(
                       policy='per_request', bandwidth=1, links=['../other'])})},
                   instances=[dict(id='s', template='store')])
        with self.assertRaisesRegex(ValueError, 'escapes root'):
            compile_architecture(doc)
