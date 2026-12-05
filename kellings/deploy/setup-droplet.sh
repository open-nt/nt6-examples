#!/bin/sh
# MIT License - see LICENSE
#
# Prepares an Ubuntu droplet to serve Kellings, once, as root:
#
#   ssh root@<droplet> 'sh -s' < kellings/deploy/setup-droplet.sh
#
# It installs nginx, makes /var/www/kellings and a "deploy" user that may write there, and enables the nginx site.
# Then put the private half of an SSH key in the repository secret DO_SSH_KEY, its public half in
# /home/deploy/.ssh/authorized_keys on the droplet, and the droplet's address in the repository variable DO_HOST:
# every push to main then publishes the game. For HTTPS with a domain, add: apt-get install -y certbot
# python3-certbot-nginx && certbot --nginx -d <domain>.
set -eu
apt-get update
apt-get install -y nginx rsync
id deploy >/dev/null 2>&1 || adduser --disabled-password --gecos "" deploy
install -d -o deploy -g deploy /var/www/kellings /home/deploy/.ssh
chmod 700 /home/deploy/.ssh
touch /home/deploy/.ssh/authorized_keys
chown deploy:deploy /home/deploy/.ssh/authorized_keys
chmod 600 /home/deploy/.ssh/authorized_keys
curl -fsSL https://raw.githubusercontent.com/open-nt/nt6-examples/main/kellings/deploy/nginx.conf \
    -o /etc/nginx/sites-available/kellings
ln -sf /etc/nginx/sites-available/kellings /etc/nginx/sites-enabled/kellings
rm -f /etc/nginx/sites-enabled/default
nginx -t
systemctl reload nginx
if command -v ufw >/dev/null 2>&1 && ufw status | grep -q active; then ufw allow 'Nginx Full'; fi
echo "Ready: add the deploy key and DO_HOST, then push to main."
