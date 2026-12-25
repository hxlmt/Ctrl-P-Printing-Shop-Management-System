import pathlib, subprocess, json
root=pathlib.Path(__file__).resolve().parent.parent
output=root/'build'
output.mkdir(exist_ok=True)
results=[]
for name in ['guest-bank','member-card','new-member-wallet','large-guest-bank','large-member-card','large-new-member-wallet','cancel','insufficient-stock']:
    try:
        p=subprocess.run([str(output/'flow_tests.exe'),name],capture_output=True,text=True,encoding='utf-8',errors='replace',timeout=15,cwd=root)
        (output/(name+'.log')).write_text(p.stdout+'\nSTDERR:\n'+p.stderr,encoding='utf-8')
        results.append(dict(scenario=name,exit=p.returncode,passed=p.returncode==0 and ('TEST PASS: '+name) in p.stdout,tail=p.stdout[-220:],stderr=p.stderr))
    except Exception as e:
        results.append(dict(scenario=name,passed=False,error=str(e)))
(output/'test-results.json').write_text(json.dumps(results,indent=2),encoding='utf-8')
print(json.dumps(results,indent=2))
raise SystemExit(0 if all(r['passed'] for r in results) else 1)

