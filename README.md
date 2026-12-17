# The Cursed Merchant

Should you draw another card or leave with your gold? The C calculator compares the expected gold from walking away, drawing normally and buying a protective charm. Merchant Mode lets you play through five rounds.

![The Cursed Merchant website](image.png)

## Run locally

From Ubuntu (WSL 2), use Git, GCC, Bash, Python 3 and curl. The container examples use Docker Desktop with Linux containers. The Kubernetes examples also need kubectl and a running local cluster.

```bash
git clone https://github.com/ddarkai/The-Cursed-Merchant.git
cd The-Cursed-Merchant
gcc -std=c17 -Wall -Wextra -Werror merchant.c -o merchant
./merchant
```

Choose 1 for the calculator or 2 for the game. To skip the menu, pass six whole numbers in order — gold cards, cursed cards, current gold, reward, protection percentage and charm price.

```bash
./merchant 7 3 50 20 40 5
```

With a 70% chance of winning, drawing normally averages 49 gold. Buying the charm leaves 45 gold. A win pays 65 and a curse leaves 18, so the protected draw averages **0.7 × 65 + 0.3 × 18 = 50.90**. Walking away guarantees 50. Advice compares the current draw only.

In Merchant Mode you start with 50 gold. The charm costs 15, protects 80% of your remaining gold and lasts one draw. A curse ends the run.

| Round | Win | Curse | Reward |
|---|---:|---:|---:|
| The Gift | 100% | 0% | 10 |
| The Temptation | 85% | 15% | 30 |
| The Bargain | 65% | 35% | 80 |
| The Greed | 40% | 60% | 250 |
| The Final Curse | 15% | 85% | 1,500 |

## Docker

Docker packages the executable and its runtime libraries into an image. A container runs an isolated instance of that image. The Dockerfile compiles and tests the C code in a GCC build stage, then copies the executable into a smaller Debian image and runs it as an unprivileged user.

```bash
docker build -t cursed-merchant:1.0 .
docker run --rm cursed-merchant:1.0 7 3 50 20 40 5
docker run --rm -it --entrypoint ./merchant cursed-merchant:1.0
```

## Website

The HTML, CSS and JavaScript interface sends requests to a local Python server. The server runs the C program in Docker and returns JSON. Use both tags so the server and Kubernetes can find the same build.

```bash
docker tag cursed-merchant:1.0 cursed-merchant:web
python3 server.py
```

Open [the website](http://127.0.0.1:8080). Keep the server running for the website tests. Stop it with Ctrl+C afterwards.

## Testing and automation

Run these commands from the repository folder in a second Ubuntu terminal.

```bash
bash test.sh
docker run --rm cursed-merchant:1.0 --test
bash test-web.sh
```

- `test.sh` compiles the program and runs eight C tests and ten command-line checks, including invalid inputs. The Docker build runs the same script.
- `--test` repeats the eight C checks inside the final image.
- `test-web.sh` checks the page, assets, calculations, charm restrictions and error responses.
- [GitHub Actions](https://github.com/ddarkai/The-Cursed-Merchant/actions) runs both workflows on pushes and pull requests. `ci.yml` verifies C and Docker results. `ci-website.yml` checks syntax, builds the web image and tests the running server.

## Kubernetes

Kubernetes schedules containers in Pods. A Job tracks successful completions. A CronJob creates Jobs on a schedule. These manifests use the local `cursed-merchant:1.0` image with `imagePullPolicy: Never`. Use the Docker Desktop kubeadm cluster and confirm the current context is `docker-desktop` before applying.

```bash
kubectl config current-context
kubectl get nodes
kubectl apply -f Job.yaml -f ParallelJob.yaml -f CronJob.yaml
kubectl wait --for=condition=complete job/merchant-job job/merchant-parallel --timeout=120s
kubectl get jobs,pods,cronjobs
kubectl logs job/merchant-job
kubectl logs -l job-name=merchant-parallel --prefix=true
```

Expect one completion for the original example and three for Round 4, with up to three Pods running at once. The CronJob runs Round 5 every five minutes. To test its template immediately, run the following once.

```bash
kubectl create job merchant-manual --from=cronjob/merchant-cronjob
kubectl wait --for=condition=complete job/merchant-manual --timeout=120s
kubectl logs job/merchant-manual
```

The expected protected values are 50.90, 236.40 and 561.15 gold respectively. Remove the exercise resources when finished.

```bash
kubectl delete cronjob merchant-cronjob --ignore-not-found
kubectl delete job merchant-job merchant-parallel merchant-manual --ignore-not-found
```

## Credits

Dion Steffens · Software Development and Operation. AI assisted with code generation, debugging, explanations, website design and artwork. Defeat audio by [@soundeffectsonabudget](https://www.tiktok.com/@soundeffectsonabudget/video/7640064283593690382).
![Screenshot of the wesbite that was built](<Screenshot 2026-12-17 205555.png>)