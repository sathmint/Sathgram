#pragma once

#include <QString>
#include <QPainter>
#include "ui/wrap/vertical_layout.h"
#include "data/data_peer.h"

namespace Sathgram {

class Mod {
public:
    static Mod &Instance();

    void load();
    void save() const;

    void buildSettingsMenu(not_null<Ui::VerticalLayout*> container);
    void drawBadge(QPainter &p, int leftX, int topY, int lineHeight) const;
    void buildProfileWidgets(not_null<Ui::VerticalLayout*> content, not_null<PeerData*> peer) const;

    bool keepDeletedMessages() const { return _saveDeleted; }
    bool needCallConfirm() const { return _confirmCalls; }
    bool hideStories() const { return _hideStories; }
    bool blockNextChannel() const { return _disableNextChannel; }

private:
    Mod() { load(); }
    QString configPath() const { return "tdata/sathgram_config.json"; }

    bool _showBadge = true;
    bool _fakeWallet = false;
    QString _balanceText = "2 450.00 TON (~$13 200)";
    bool _fakeNft = false;
    int _nftCount = 18;
    bool _saveDeleted = true;
    bool _showPeerId = true;
    bool _confirmCalls = true;
    bool _hideStories = false;
    bool _disableNextChannel = true;
};

} // namespace Sathgram
